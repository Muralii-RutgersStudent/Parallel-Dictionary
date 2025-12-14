import matplotlib.pyplot as plt
import re
import os
import sys

def parse_results(filename):
    data = {'seq': [], 'file': [], 'intra': []}
    current_threads = 0
    current_mode = ''
    
    try:
        with open(filename, 'r') as f:
            lines = f.readlines()
            
        for line in lines:
            line = line.strip()
            if line.startswith('Threads:'):
                current_threads = int(line.split(':')[1].strip())
            elif line.startswith('Mode:'):
                current_mode = line.split(':')[1].strip()
            elif line.startswith('Elapsed time:'):
                # Handle 's' suffix if present
                time_str = line.split(':')[1].strip()
                if time_str.endswith('s'):
                    time_str = time_str[:-1]
                time_s = float(time_str)
                
                if current_mode == 'seq':
                    data['seq'].append(time_s)
                elif current_mode == 'file':
                    data['file'].append((current_threads, time_s))
                elif current_mode == 'intra':
                    data['intra'].append((current_threads, time_s))
    except FileNotFoundError:
        print(f"Error: File {filename} not found.")
        sys.exit(1)
                
    return data

def plot_results(data, output_file='benchmark_plot.png'):
    plt.figure(figsize=(10, 6))
    
    # Plot Sequential (baseline)
    if data['seq']:
        # Taking the average if multiple seq runs, though file usually has one block
        seq_time = sum(data['seq']) / len(data['seq'])
        plt.axhline(y=seq_time, color='r', linestyle='--', label=f'Sequential ({seq_time:.5f}s)')
    
    # Plot File-level
    if data['file']:
        # Sort by threads
        sorted_file = sorted(data['file'], key=lambda x: x[0])
        threads, times = zip(*sorted_file)
        plt.plot(threads, times, marker='o', linestyle='-', label='File-level Parallel')
        
    # Plot Intra-file
    if data['intra']:
        sorted_intra = sorted(data['intra'], key=lambda x: x[0])
        threads, times = zip(*sorted_intra)
        plt.plot(threads, times, marker='s', linestyle='-', label='Intra-file Parallel')
    
    plt.xlabel('Number of Threads')
    plt.ylabel('Elapsed Time (seconds)')
    plt.title('Benchmark Results: Execution Time vs Threads')
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(output_file, dpi=300)
    print(f"Plot saved to {output_file}")

if __name__ == '__main__':
    # Assuming script is run from project root, so data file is in current dir
    # If run from scripts/ dir, we might need to look up one level.
    # We will try current dir first.
    
    input_file = 'benchmark_results.txt'
    if not os.path.exists(input_file):
        # Check parent dir just in case
        if os.path.exists(os.path.join('..', input_file)):
            input_file = os.path.join('..', input_file)
    
    print(f"Reading from {input_file}...")
    results = parse_results(input_file)
    plot_results(results)
