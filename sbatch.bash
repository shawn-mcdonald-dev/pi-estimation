#!/bin/bash
#SBATCH --job-name=pi_leibniz_runs
#SBATCH --output=pi_leibniz_runs.%j.out
#SBATCH --partition=compute
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=1
#SBATCH --mem=1GB
#SBATCH --account=ccu108
#SBATCH --time=00:05:00

module purge
module load cpu
module load slurm
module load gcc/10.2.0

N_VALUES=(1000 2000 4000 8000 16000 32000 64000 128000 256000 512000)
NUM_RUNS=5

echo "n,run,time_seconds,pi_estimate"

for n in "${N_VALUES[@]}"; do
    for ((run=1; run<=NUM_RUNS; run++)); do
        export RUN_ID=$run
        ./pi "$n"
    done
done
