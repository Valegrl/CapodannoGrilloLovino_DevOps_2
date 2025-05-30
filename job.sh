#!/bin/bash

#SBATCH --job-name=run-Singularity-container                        # Job name
#SBATCH --cpus-per-task=1                                           # Set the number of CORES per task
#SBATCH --nodes=1                                                   # number of nodes
#SBATCH --ntasks=1                                                  # number of tasks
#SBATCH --time=00:10:00                                             # Set a limit on the total run time
#SBATCH --output=output.txt       ## Stdout
#SBATCH --error=error.txt         ## Stderr

# Redundant but checks if already loaded
module load singularity

singularity run Singularity.sif img/input . Lightness
