#!/bin/bash

## Copyright 2025 Valegrl
##
## Licensed under the Apache License, Version 2.0 (the "License");
## you may not use this file except in compliance with the License.
## You may obtain a copy of the License at
##
##      http://www.apache.org/licenses/LICENSE-2.0
##
## Unless required by applicable law or agreed to in writing, software
## distributed under the License is distributed on an "AS IS" BASIS,
## WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
## See the License for the specific language governing permissions and
## limitations under the License.

#SBATCH --job-name=run-Singularity-container                      
#SBATCH --cpus-per-task=1                                           
#SBATCH --nodes=1                                                   
#SBATCH --ntasks=1                                                 
#SBATCH --time=00:10:00                                             
#SBATCH --output=out%j.out       ## Stdout
#SBATCH --error=err%j.err        ## Stderr

## Redundant but checks if already loaded
module load singularity

singularity run Singularity.sif data/input data/output Lightness
