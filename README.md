# Grayscale Image Conversion Utility

This project provides a utility to convert `.ppm` images to `.pgm` format using various grayscale conversion methods. The tool processes all `.ppm` images in a specified input folder and saves the converted `.pgm` images in an output folder.

---

## Features

- **Supported Grayscale Methods**:
  - `Lightness`: Average of the brightest and darkest color channels.
  - `Average`: Mean of all three color channels.
  - `Luminosity`: Weighted average emphasizing green, followed by red, and then blue.
  - `Desaturation`: Average of the maximum and minimum color channel values.
  - `RedChannel`: Uses the red channel as the grayscale value.
  - `GreenChannel`: Uses the green channel as the grayscale value.
  - `BlueChannel`: Uses the blue channel as the grayscale value.

- **Batch Processing**:
  - Converts all `.ppm` images in the input folder.
  - Saves the converted `.pgm` images in the output folder.

- **Some Error Handling stuff (already handled for you):**:
  - Validates input arguments.
  - Handles invalid grayscale methods.
  - Skips files that cannot be read or written.

---

## Usage

### Command-Line Syntax

```bash
./convert_grayscale <input_folder> <output_folder> <grayscale_method>
```

## Team Members and Roles

Our development team is composed of three MSc students who collaborated closely (roles often overlapping) to implement testing, automation, and integration:

* **Mario Capodanno** – CI/CD Coordinator
* **Valerio Grillo** – Testing Coordinator
* **Emanuele Lovino** – Automation Coordinator

*(All team members contributed to testing, automation, and integration efforts. Sharing responsibilities helped us to work in parallel.)*

## Challenges Faced

During development our team encountered several challenges. We document them here along with how we addressed them:

**Challenges Faced**

* **GitHub Actions usage.**
Although the core CI logic was familiar, put together caches, artifacts, job dependencies, and environment variables took several iterations. We consulted the GitHub Actions documentation and conducted some trial-and-error runs to resolve the issue.

* **Cluster access (OTP verification & expiring certificates).**
Accessing the HPC cluster required a short-lived SSH certificate issued via an OTP-protected workflow. Managing the certificate chain, automating `scp`/`ssh` with `expect`, and guarding against expiration windows was non-trivial. We manage this issue reading at both the cluster security docs and Smallstep’s examples.

* **Resolution test method ambiguity.**
The resolution test method had changed compared to the original repository. The previously working method was removed, but a broken reference remained (now pointing to the working method) causing confusion. Our own test cases depended on both the old implementation and the previous method name. Given this inconsistency, we opted to report only the provided test cases. We deliberately avoided replicating them by hardcoding expected values, as this is considered bad practice and goes against good testing principles.



## CI/CD Pipeline Overview

This repository ships with a **GitHub Actions** workflow (`.github/workflows/ci.yml`) that automates the full build–test–package–deploy cycle for the image-conversion application.
The pipeline is split into three independent jobs that run sequentially:

| Job                  | Purpose                                                                                                                                                               | Key Outputs                                          |
| -------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------- |
| **`build-and-test`** | *Compile* the C++ project with CMake and run unit tests on Ubuntu-latest.                                                                                             | - Build<br>- Google tests|
| **`singularity`**    | Build Singularity 3.8 containers **inside the CI runner**, perform a smoke-test, and upload the final `Singularity.sif` image as an artifact.                         | `Singularity.sif` artifact (compressed)              |
| **`cluster`**        | Download the SIF artifact, bundle the dataset + batch script into a ZIP, and securely upload the package to a remote HPC cluster where it is submitted with `sbatch`. | Job submission on cluster                            |

---

### 1. Build & Test (`build-and-test`)

1. **Checkout** sources (including the Googletest submodule).
2. **Cache** the `build/` directory and the system package cache to speed up subsequent runs.
3. Install minimal **build dependencies** (`cmake`, `build-essential`).
4. **Configure** with `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
5. **Build** the target with `cmake --build build`.
6. **Run unit tests** via `ctest`, surfacing failures in the Actions UI.

> Passing this stage is a prerequisite for containerization and deployment.

---

### 2. Build Singularity Image (`singularity`)

1. **Replicate checkout** so the job is self-contained.
2. Install **tool-chain prerequisites** (libseccomp, squashfs-tools, etc.).
3. Download and install **Go 1.17.3**, then compile and install **Singularity 3.8.7** from source.
4. **Build** the container:
   `sudo singularity build Singularity.sif Singularity.def`
5. **Smoke-test** the container locally:
   `singularity run Singularity.sif data/input data/output Lightness`
6. **Upload** the resulting `.sif` file as a versioned workflow **artifact** for use in downstream jobs or manual download.

---

### 3. Deploy to HPC Cluster (`cluster`)

After the container is proven, the workflow:

1. Downloads the previously-built `Singularity.sif`.

2. Bundles the container, sample I/O folders, and `job.sh` into `SE4HPC_project_part2.zip`.

3. Installs `expect` to automate interactive SSH operations.

4. **Re-creates SSH credentials** from GitHub Secrets:

   | Secret             | Description                                          |
   | ------------------ | ---------------------------------------------------- |
   | `SSH_PRIVATE_KEY`  | Private key that matches the short-lived certificate |
   | `SSH_PUBLIC_KEY`   | Corresponding public key                             |
   | `SSH_CERTIFICATE`  | 12-hour Smallstep-issued cert (`id_rsa-cert.pub`)    |
   | `SSH_PASSPHRASE`   | Passphrase protecting the private key                |
   | `CLUSTER_USERNAME` | Your cluster login                                   |
   | `CLUSTER_HOST`     | Cluster front-end hostname                           |
   | `CLUSTER_PSW`     | Cluster front-end password                           |

5. Uses **`scp`** (wrapped by an expect script) to upload the ZIP.

6. Opens an **interactive SSH** session (also via expect) to:

   * Unzip the package
   * `module load singularity`
   * Submit the batch job with `sbatch job.sh`

7. Exits the cluster session, letting Slurm schedule the workload.