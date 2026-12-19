g++ -std=c++17 *.cpp -o cpu_sim
.\cpu_sim.exe

# Process Management
# add process: takes arrival_time, burst_time, and priority to add a new process
# modify process: takes process_id, new_arrival, new_burst, and new_priority to update an existing process
# delete process: takes process_id to remove a process
# display processes: displays all registered processes in a table

# Example (Process Management)
add process 0 5 2
add process 2 3 1
add process 1 5 3
display processes
modify process P2 2 4 1
delete process P2
display processes


# CPU Scheduling Algorithms
# run fcfs: First Come, First Served (non-preemptive)
# run sjf: Shortest Job First (non-preemptive)
# run srtf: Shortest Remaining Time First (preemptive)
# run priority: Priority Scheduling (non-preemptive)
# run rr <quantum>: Round Robin with a specified time quantum (preemptive)

# Example (Scheduling Algorithms)
run fcfs
run sjf
run srtf
run priority
run rr 2


# Banker's Algorithm (Deadlock Avoidance)
# banker demo: loads a predefined demo state with processes, allocation, max, and available resources
# banker safe: checks whether the current state is safe and prints a safe sequence if one exists
# banker req <pid> <r1> <r2> <r3>: tests a resource request for a process (grants if safe, denies/rolls back if unsafe)

# Example (Banker's Algorithm)
banker demo
banker safe
banker req 1 1 0 2
banker req 0 3 3 0
banker req 0 2 3 0


# Utility Commands
# help: displays the list of available terminal commands
# exit: exits the CPU-SIM terminal

# Example (Utility)
help
exit
