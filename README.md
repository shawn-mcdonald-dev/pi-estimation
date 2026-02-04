# Pi Estimation using Leibniz series
*CSCI 473*
*Spring 2026*

### Usage
1. Compile C program
`make clean all`

2. Run job using sbatch
`sbatch sbatch.bash`
This should have created a `.out` file, where you may view the results

**If you want to create plots:**

3. Install python dependencies
`python3 -m venv .env`
`source .env/bin/activate`
`pip install -r requirements.txt`

4. Visualize results
`python3 plot_results.py`