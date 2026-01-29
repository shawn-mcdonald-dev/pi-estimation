#!/bin/bash
#SBATCH --job-name="pi_leibniz_runs"
#SBATCH --output="pi_leibniz_runs.%j.%N.out"
#SBATCH --partition=compute
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=1GB
#SBATCH --account=ccu108
#SBATCH --export=ALL
#SBATCH -t 00:05:00

# -------------------------------
# Module setup
# -------------------------------
module purge
module load cpu
module load slurm
module load gcc/10.2.0

# -------------------------------
# Run experiments
# -------------------------------
echo "Starting pi estimation experiments"
echo "-----------------------------------------"

i=0
n=1000   # start at 1e3

for ((x=1; x<=10; x+=1))
do
    ((i++))
    echo "Running experiment $i with n = $n"

    ./pi $n

    echo "-----------------------------------------"

    # Increase n by a factor of 10
    n=$((n * 10))
done

echo "All experiments completed"
