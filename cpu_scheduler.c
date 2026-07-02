#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
/*
 * Student name : Britney Chen
 * Student ID : 251271876
 * Purpose : CPU Scheduling Algorithms
*/

typedef struct {
    char id[10];                
    int arrival_time;          
    int burst_time;            
    int original_burst_time; // For calculating turnaround time.
    int waiting_time;          
    int turnaround_time;       
} Process;

int get_arrival_time_from_id(const char *id);
int read_csv(const char *filename, Process processes[]);

int get_arrival_time_from_id(const char *id) {
    return atoi(id + 1);
}

int read_csv(const char *filename, Process processes[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening input file");
        return 0;
    }
    char line[128];
    int count = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        if (count >= MAX_PROCESSES) {
            printf("Reached MAX_PROCESSES limit (%d)\n", MAX_PROCESSES);
            break;
        }
        char process_id[8];
        int burst_time;
        if (sscanf(line, " %7[^,] , %d", process_id, &burst_time) != 2) {
            continue;
        }
        Process *p = &processes[count];
        strcpy(p -> id, process_id);
        p -> arrival_time = get_arrival_time_from_id(process_id);
        p -> burst_time = burst_time;
        p -> original_burst_time = burst_time;
        p -> waiting_time = 0;
        p -> turnaround_time = 0;
        count++;
    }
    fclose(file);
    return count;
}

// First-Come, First-Served Algorithm
void run_fcfs(Process processes[], int count) {
    int time = 0;
    int finished_count = 0;
    printf("First-Come, First-Served\n");
    while (finished_count < count) {
        int current_index = -1;
        for (int i = 0; i < count; i++) {
            if (processes[i].burst_time > 0 &&
                processes[i].arrival_time <= time) {
                if (current_index == -1 ||
                    processes[i].arrival_time < processes[current_index].arrival_time ||
                    (processes[i].arrival_time == processes[current_index].arrival_time && i < current_index)) {
                    current_index = i;
                }
            }
        }
        // Show CPU idle if there are no executable process.
        if (current_index == -1) {
            printf("T%d: CPU idle\n", time);
            time++;
            continue;
        }
        /* Update waiting & turnaround time for all arrived processes:
         * - Turnaround increases for every arrived process
         * - If this process is executing, reduce burst time
         * - Otherswise increase waiting time
        */
        for (int i = 0; i < count; i++) {
            if (processes[i].arrival_time <= time && processes[i].burst_time > 0) {
                processes[i].turnaround_time++;
                if (i == current_index) {
                    processes[i].burst_time--;
                    if (processes[i].burst_time == 0) {
                        finished_count++;
                    }
                } else {
                    processes[i].waiting_time++;
                }
            }
        }
        Process *p = &processes[current_index];
        printf("T%d : %s - Burst left %d, Wait time %d, Turnaround time %d\n",
               time, p -> id, p -> burst_time,
               p -> waiting_time, p -> turnaround_time);
        time++;
    }
    int total_waiting = 0;
    int total_turnaround = 0;
    printf("\n");
    for (int i = 0; i < count; i++) {
        Process *p = &processes[i];
        total_waiting += p -> waiting_time;
        total_turnaround += p -> turnaround_time;
        printf("%s\n", p -> id);
        printf("        Waiting time:          %d\n", p -> waiting_time);
        printf("        Turnaround time:       %d\n\n", p -> turnaround_time);
    }
    double average_waiting = (double) total_waiting / count;
    double average_turnaround = (double) total_turnaround / count;
    printf("Total average waiting time:     %.1f\n", average_waiting);
    printf("Total average turnaround time:  %.1f\n", average_turnaround);
}

// Shortest Job First Algorithm
void run_sjf(Process processes[], int count) {
    int time = 0;
    int finished_count = 0;
    int current_index = -1;
    printf("Shortest Job First\n");
    while (finished_count < count) {
        if (current_index == -1) {
            int best_index = -1;
            for (int i = 0; i < count; i++) {
                if (processes[i].burst_time > 0 &&
                    processes[i].arrival_time <= time) {
                    if (best_index == -1 ||
                        processes[i].burst_time < processes[best_index].burst_time ||
                        (processes[i].burst_time == processes[best_index].burst_time &&
                         processes[i].arrival_time < processes[best_index].arrival_time) ||
                        (processes[i].burst_time == processes[best_index].burst_time &&
                         processes[i].arrival_time == processes[best_index].arrival_time &&
                         i < best_index)) {
                        best_index = i;
                    }
                }
            }
            current_index = best_index;
        }
        // Show CPU idle if there are no executable process.
        if (current_index == -1) {
            printf("T%d: CPU idle\n", time);
            time++;
            continue;
        }
        /* Update waiting & turnaround time for all arrived processes:
         * - Turnaround increases for every arrived process
         * - If this process is executing, reduce burst time
         * - Otherswise increase waiting time
        */
        for (int i = 0; i < count; i++) {
            if (processes[i].arrival_time <= time &&
                processes[i].burst_time > 0) {
                processes[i].turnaround_time++;
                if (i == current_index) {
                    processes[i].burst_time--;
                } 
                else {
                    processes[i].waiting_time++;
                }
            }
        }
        Process *p = &processes[current_index];
        printf("T%d: %s - Burst left %d, Wait time %d, Turnaround time %d\n",
               time, p -> id, p -> burst_time,
               p -> waiting_time, p -> turnaround_time);
        if (p -> burst_time == 0) {
            finished_count++;      
            current_index = -1;
        }
        time++;
    }
    int total_waiting = 0;
    int total_turnaround = 0;
    printf("\n");
    for (int i = 0; i < count; i++) {
        Process *p = &processes[i];
        total_waiting += p -> waiting_time;
        total_turnaround += p -> turnaround_time;
        printf("%s\n", p -> id);
        printf("        Waiting time:          %d\n", p -> waiting_time);
        printf("        Turnaround time:       %d\n\n", p -> turnaround_time);
    }
    double average_waiting = (double) total_waiting / count;
    double average_turnaround = (double) total_turnaround / count;
    printf("Total average waiting time:     %.1f\n", average_waiting);
    printf("Total average turnaround time:  %.1f\n", average_turnaround);
}

// Round Robin Algorithm
void run_rr(Process processes[], int count, int time_quantum) {
    int time = 0;
    int finished_count = 0;
    int queue[MAX_PROCESSES];
    int front = 0;
    int back = 0;
    int queue_size = 0;
    int current_index = -1;    
    int time_in_slice = 0;      
    printf("Round Robin with Quantum %d\n", time_quantum);
    while (finished_count < count) {
        for (int i = 0; i < count; i++) {
            if (processes[i].arrival_time == time && processes[i].burst_time > 0) {
                if (queue_size < MAX_PROCESSES) {
                    // Add process i to the ready queue (circular queue)
                    queue[back] = i;
                    back = (back + 1) % MAX_PROCESSES;
                    queue_size++;
                }
            }
        }
        if (current_index == -1 && queue_size > 0) {
            current_index = queue[front];
            front = (front + 1) % MAX_PROCESSES;
            queue_size--;
            time_in_slice = 0;
        }
        // Show CPU idle if there are no executable process.
        if (current_index == -1) {
            printf("T%d: CPU idle\n", time);
            time++;
            continue;
        }
        /* Update waiting & turnaround time for all arrived processes:
         * - Turnaround increases for every arrived process
         * - If this process is executing, reduce burst time
         * - Otherswise increase waiting time
        */
        for (int i = 0; i < count; i++) {
            if (processes[i].arrival_time <= time &&
                processes[i].burst_time > 0) {
                processes[i].turnaround_time++;
                if (i == current_index) {
                    processes[i].burst_time--;
                }
                else {
                    processes[i].waiting_time++;
                }
            }
        }
        Process *p = &processes[current_index];
        printf("T%d: %s - Burst left %d, Wait time %d, Turnaround time %d\n",
               time, p -> id, p -> burst_time,
               p -> waiting_time, p -> turnaround_time);
        time_in_slice++;
        if (p -> burst_time == 0) {
            finished_count++;
            current_index = -1;
            time_in_slice = 0;
        } 
        else if (time_in_slice == time_quantum) {
            if (queue_size < MAX_PROCESSES) {
                queue[back] = current_index;
                back = (back + 1) % MAX_PROCESSES;
                queue_size++;
            }
            current_index = -1;
            time_in_slice = 0;
        }
        time++;
    }
    int total_waiting = 0;
    int total_turnaround = 0;
    printf("\n");
    for (int i = 0; i < count; i++) {
        Process *p = &processes[i];
        total_waiting += p -> waiting_time;
        total_turnaround += p -> turnaround_time;
        printf("%s\n", p -> id);
        printf("        Waiting time:          %d\n", p -> waiting_time);
        printf("        Turnaround time:       %d\n\n", p -> turnaround_time);
    }
    double average_waiting = (double) total_waiting / count;
    double average_turnaround = (double) total_turnaround / count;
    printf("Total average waiting time:     %.1f\n", average_waiting);
    printf("Total average turnaround time:  %.1f\n", average_turnaround);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr,
                "Usage:\n"
                "  %s -f input.csv           # FCFS\n"
                "  %s -s input.csv           # SJF\n"
                "  %s -r Q input.csv         # Round Robin with quantum Q\n",
                argv[0], argv[0], argv[0]);
        return 1;
    }
    if (argv[1][0] != '-') {
        fprintf(stderr, "First argument must be -f, -s, or -r.\n");
        return 1;
    }
    char mode = argv[1][1]; 
    int time_quantum = 0;
    const char *filename = NULL;
    if (mode == 'r') {
        if (argc != 4) {
            fprintf(stderr, "Round Robin usage: %s -r quantum input.csv\n", argv[0]);
            return 1;
        }
        time_quantum = atoi(argv[2]);
        if (time_quantum <= 0) {
            fprintf(stderr, "invalid time quantum.\n");
            return 1;
        }
        filename = argv[3];
    }
    else if (mode == 'f' || mode == 's') {
        if (argc != 3) {
            fprintf(stderr, "Usage: %s -%c input.csv\n", argv[0], mode);
            return 1;
        }
        filename = argv[2];
    }
    else {
        fprintf(stderr, "invalid scheduling algorithm.'-%c'. Use -f, -s, or -r.\n", mode);
        return 1;
    }
    Process processes[MAX_PROCESSES];
    int count = read_csv(filename, processes);
    if (count <= 0) {
        fprintf(stderr, "No processes loaded from %s\n", filename);
        return 1;
    }
    switch (mode) {
        case 'f':
            run_fcfs(processes, count);
            break;
        case 's':
            run_sjf(processes, count);
            break;
        case 'r':
            run_rr(processes, count, time_quantum);
            break;
    }
    return 0;
}
