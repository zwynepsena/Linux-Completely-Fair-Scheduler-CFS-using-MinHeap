#include <stdlib.h>
#include "../include/scheduler.h"

static int compare(const void* a, const void* b) {
    const Process* p1 = (const Process*)a;
    const Process* p2 = (const Process*)b;
    return p1->vruntime - p2->vruntime;
}

Scheduler* create_scheduler(int capacity) {
    Scheduler* scheduler = (Scheduler*)malloc(sizeof(Scheduler));
    if (!scheduler) return NULL;

    scheduler->process_queue = heap_create(capacity, sizeof(Process), compare);

    if (!scheduler->process_queue) {
        free(scheduler);
        return NULL;
    }

    scheduler->time_slice = 10;
    scheduler->current_process = NULL;

    return scheduler;
}

void destroy_scheduler(Scheduler* scheduler) {
    if (scheduler) {
        heap_destroy(scheduler->process_queue);
        if (scheduler->current_process) free(scheduler->current_process);
        free(scheduler);
    }
}

void schedule_process(Scheduler* scheduler, Process process) {
    heap_insert(scheduler->process_queue, &process);
}

Process* get_next_process(Scheduler* scheduler) {
    if (scheduler->current_process) {
        scheduler->current_process->is_running = false; 
        heap_insert(scheduler->process_queue, scheduler->current_process);
    }

    if (!scheduler->current_process) 
        scheduler->current_process = (Process*)malloc(sizeof(Process));

    if (!heap_extract_min(scheduler->process_queue, scheduler->current_process)) {
        free(scheduler->current_process);
        scheduler->current_process = NULL;
        return NULL;
    }

    scheduler->current_process->is_running = true;
    return scheduler->current_process;
}

void tick(Scheduler* scheduler) {
    if (scheduler->current_process) {
        update_vruntime(scheduler->current_process, scheduler->time_slice);

        if (scheduler->current_process->is_running == false) {
            heap_insert(scheduler->process_queue, scheduler->current_process);
            scheduler->current_process = NULL;
        }
    }

    if (!scheduler->current_process) 
        get_next_process(scheduler);
}