#include <stdbool.h>
#include <stdio.h>

#define MAX_PROCESSES 10
#define NUM_QUEUES 3

typedef struct {
  int pid;
  int arrivalTime;
  int totalTime;
  int timeLeft;
  int currentQueue;
  int timeInQueue;
  int firstRun;
  int finishTime;
} Process;

typedef struct {
  Process *processes[MAX_PROCESSES];
  int front;
  int rear;
  int qtd;
  int quantum;
  int allotment;
} Queue;

typedef struct {
  Queue queues[NUM_QUEUES];
  int currentTime;
  int boostInterval;
  int timeSinceBoost;
} MLFQ;

void addProcesses(Process *p, Queue *q) {
  if (q->qtd >= MAX_PROCESSES) {
    printf("Queue is full\n");
    return;
  }
  q->processes[q->rear] = p;
  q->rear = (q->rear + 1) % MAX_PROCESSES;
  q->qtd++;
}

Process *removeProcesses(Queue *q) {
  if (q->qtd == 0) {
    return NULL;
  }
  Process *p = q->processes[q->front];
  q->front = (q->front + 1) % MAX_PROCESSES;
  q->qtd--;
  return p;
}

void queueInit(Queue *q, int quantum, int allotment) {
  q->front = 0;
  q->rear = 0;
  q->qtd = 0;
  q->allotment = allotment;
  q->quantum = quantum;
}

void runBoost(MLFQ *mlfq) {
  for (int i = 1; i < NUM_QUEUES; i++) {
    while (mlfq->queues[i].qtd > 0) {
      Process *p = removeProcesses(&mlfq->queues[i]);
      if (p == NULL)
        break;

      p->currentQueue = 0;
      p->timeInQueue = 0; // reseta o tempo na fila pq rodou o boost
      addProcesses(p, &mlfq->queues[0]);
      printf("  P%d moved from Q%d -> Q0\n", p->pid, i);
    }
  }
}

void mlfqInit(MLFQ *mlfq, int boost_interval) {
  queueInit(&mlfq->queues[0], 4, 8);
  queueInit(&mlfq->queues[1], 8, 16);
  queueInit(&mlfq->queues[2], 12, 24);

  mlfq->currentTime = 0;
  mlfq->boostInterval = boost_interval;
  mlfq->timeSinceBoost = 0;
}

void runMLFQ(Process processes[], MLFQ *mlfq, int numProcesses) {
  int finished = 0;

  while (finished < numProcesses) {
    mlfq->timeSinceBoost++;

    for (int i = 0; i < numProcesses; i++) {
      if (processes[i].arrivalTime == mlfq->currentTime &&
          processes[i].timeLeft > 0) { // só adiciona se ainda não terminou
        processes[i].currentQueue = 0;
        processes[i].timeInQueue = 0;
        addProcesses(&processes[i], &mlfq->queues[0]);
        printf("[t=%d] P%d arrived, added at Q0\n", mlfq->currentTime,
               processes[i].pid);
      }
    }

    if (mlfq->timeSinceBoost >= mlfq->boostInterval) {
      runBoost(mlfq);
      mlfq->timeSinceBoost = 0;
    }
    Process *p = NULL;
    int queue_idx = -1;

    for (int i = 0; i < NUM_QUEUES; i++) {
      if (mlfq->queues[i].qtd > 0) {
        p = removeProcesses(&mlfq->queues[i]);
        queue_idx = i;
        break;
      }
    }

    if (p == NULL) {
      printf("[t=%d] Idle\n", mlfq->currentTime);
      mlfq->currentTime++;
      continue;
    }

    printf("[t=%d] P%d running at Q%d (timeLeft=%d, timeInQueue=%d/%d)\n",
           mlfq->currentTime, p->pid, queue_idx, p->timeLeft, p->timeInQueue,
           mlfq->queues[queue_idx].allotment);

    if (p->firstRun == -1) {
      p->firstRun = mlfq->currentTime;
    }

    p->timeLeft--;
    p->timeInQueue++;
    mlfq->currentTime++;

    if (p->timeLeft == 0) {
      p->finishTime = mlfq->currentTime;
      printf("[t=%d] P%d finished\n", mlfq->currentTime, p->pid);
      finished++;
      continue; // não coloca de volta
    }

    if (p->timeInQueue >= mlfq->queues[queue_idx].allotment) {
      if (queue_idx < NUM_QUEUES - 1) {
        // descendo o processor de fila
        p->currentQueue = queue_idx + 1;
        p->timeInQueue = 0; // RESETA contador
        addProcesses(p, &mlfq->queues[p->currentQueue]);
        printf("[t=%d] P%d moved down: Q%d -> Q%d (allotment esgotado)\n",
               mlfq->currentTime, p->pid, queue_idx, p->currentQueue);
      } else {
        addProcesses(p, &mlfq->queues[queue_idx]);
      }
    } else {
      addProcesses(p, &mlfq->queues[queue_idx]);
    }
  }
}

int main() {
  MLFQ mlfq;
  mlfqInit(&mlfq, 20); // boost a cada 20 ticks

  Process processes[] = {
      {1, 0, 10, 10, 0, 0, -1, -1}, // P1: chega em 0, precisa 10 ticks
      {2, 2, 6, 6, 0, 0, -1, -1},   // P2: chega em 2, precisa 6 ticks
      {3, 4, 8, 8, 0, 0, -1, -1}    // P3: chega em 4, precisa 8 ticks
  };
  int numProcesses = 3;
  printf("Q0: quantum=%d, allotment=%d\n", mlfq.queues[0].quantum,
         mlfq.queues[0].allotment);
  printf("Q1: quantum=%d, allotment=%d\n", mlfq.queues[1].quantum,
         mlfq.queues[1].allotment);
  printf("Q2: quantum=%d, allotment=%d\n", mlfq.queues[2].quantum,
         mlfq.queues[2].allotment);
  printf("Boost interval: %d\n\n", mlfq.boostInterval);

  runMLFQ(processes, &mlfq, numProcesses);
  return 0;
}
