#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Player {
    char firstName[50];
    char secondName[50];
    int points;
} Player;

typedef struct Team {
    char name[100];
    float score;
    int playerCount;
    Player* players;
} Team;

typedef struct TopTeam {
    char name[100];
    float score;
} TopTeam;

typedef struct Node {
    Team* team;
    struct Node* next;
} Node;

typedef struct Match {
    Team* team1;
    Team* team2;
} Match;

typedef struct QueueNode {
    Match* match;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

typedef struct StackNode {
    Team* team;
    struct StackNode* next;
} StackNode;

typedef struct Stack {
    StackNode* top;
} Stack;

Node* createNode(Team* team) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->team = team;
    node->next = NULL;
    return node;
}

void addToList(Node** head, Team* team) { //adauga nod la finalul listei
    Node* newNode = createNode(team);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
}

int nearestPowerOf2(int n) {
    int p = 1;
    while (p <= n) p *= 2;
    return p / 2;
}

void removeMinScore(Node** head) {
    if (*head == NULL) return;

    Node* current = *head;
    float minScore = current->team->score;
    while (current != NULL) {
        if (current->team->score < minScore) {
            minScore = current->team->score;
        }
        current = current->next;
    }

    Node* prevToDelete = NULL;
    Node* toDelete = NULL;
    Node* prev = NULL;
    current = *head;

    while (current != NULL) {
        if (current->team->score == minScore) {
            prevToDelete = prev;
            toDelete = current;
        }
        prev = current;
        current = current->next;
    }

    if (prevToDelete == NULL) {
        *head = toDelete->next; //daca nu are prev adica daca e cap il sterg si urmatorul devine cap
    } else {
        prevToDelete->next = toDelete->next; // daca nu e cap trec peste acel nod
    }

    free(toDelete->team->players);
    free(toDelete->team);
    free(toDelete);
}

int listSize(Node* head) { //sa stiu cate echipe am intial
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}   

Queue* createQueue() { //coada goala sa pun meciurile in ea
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}

void enqueue(Queue* q, Match* match) { // adaug un meci la finalul cozii
    QueueNode* node = (QueueNode*)malloc(sizeof(QueueNode));
    node->match = match;
    node->next = NULL;
    if (q->rear == NULL) { //daca coada e goala 
        q->front = node;
        q->rear = node;
        return;
    }
    q->rear->next = node;
    q->rear = node;
}

Match* dequeue(Queue* q) {
    if (q->front == NULL) return NULL;
    QueueNode* node = q->front;  // salvez primul nod ca sa pot lua meciul din el
    Match* match = node->match; //salvez meciul ca sa poata fi jucat
    q->front = q->front->next;

    if (q->front == NULL) q->rear = NULL;
    free(node);
    return match;
}

Stack* createStack() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->top = NULL;
    return s;
}

void push(Stack* s, Team* team) { // pune o echipa in varful stivei
    StackNode* node = (StackNode*)malloc(sizeof(StackNode));
    node->team = team;
    node->next = s->top;
    s->top = node;
}

Team* pop(Stack* s) { //scot elem din varful stivei 
    if (s->top == NULL) return NULL;
    StackNode* node = s->top;
    Team* team = node->team;
    s->top = s->top->next;
    free(node);
    return team;
}

int queueSize(Queue* q) { // numara cate meciuri sunt in coada ca sa stiu daca mai sunt meciuri de jucat 
    int count = 0;
    QueueNode* current = q->front;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

int stackSize(Stack* s) { //numara cate meciuri mai sunt in stiva ca sa stiu cand ajung la 8 echipe 
    int count = 0;
    StackNode* current = s->top;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

int compareTopTeams(const void* a, const void* b) { // sorteaza echipele din top 8 dupa scor descrescator 
    TopTeam* teamA = (TopTeam*)a;
    TopTeam* teamB = (TopTeam*)b;

    if (teamA->score < teamB->score) return 1;
    if (teamA->score > teamB->score) return -1;
    return strcmp(teamB->name, teamA->name);
}

Node* readTeams(FILE* dFile) {  // citesc fiecare echipa din fisier, calculez scorul echipei si ii aduag in lista 
    int n;
    fscanf(dFile, "%d", &n);

    Node* head = NULL;

    for (int i = 0; i < n; i++) {
        Team* team = (Team*)malloc(sizeof(Team));

        fscanf(dFile, "%d ", &team->playerCount);
        fgets(team->name, 100, dFile);
        team->name[strcspn(team->name, "\n")] = 0;
        int len = strlen(team->name);
        while (len > 0 && team->name[len-1] == ' ') {
            team->name[--len] = 0;
        }

        team->players = (Player*)malloc(team->playerCount * sizeof(Player));
        int totalPoints = 0;

        for (int j = 0; j < team->playerCount; j++) {
            fscanf(dFile, "%s %s %d",
                team->players[j].firstName,
                team->players[j].secondName,
                &team->players[j].points);
            totalPoints += team->players[j].points;
        }

        team->score = (float)totalPoints / team->playerCount;
        addToList(&head, team);
    }

    return head;
}

Node* reverseList(Node* head) { // inversez lista pt ca asa cere cheker ul
    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

int main(int argc, char* argv[]) {
    FILE* cFile = fopen(argv[1], "r");
    int task1, task2, task3, task4;
    fscanf(cFile, "%d %d %d %d", &task1, &task2, &task3, &task4);
    fclose(cFile);

    FILE* dFile = fopen(argv[2], "r");
    FILE* outFile = fopen(argv[3], "w");

    Node* head = readTeams(dFile);

    /* TASK 1 */
    if (task1 == 1 && task2 == 0) {
        int n = listSize(head);
        int target = nearestPowerOf2(n);
        while (listSize(head) > target) {
            removeMinScore(&head);
        }

        head = reverseList(head);

        Node* current = head;
        while (current != NULL) {
            fprintf(outFile, "%s\n", current->team->name);
            current = current->next;
        }
    }

    /* TASK 2 */
    if (task1 == 1 && task2 == 1) {
        int n = listSize(head);
        int target = nearestPowerOf2(n);
        while (listSize(head) > target) {
            removeMinScore(&head);
        }

        head = reverseList(head);

        int round = 1;

        Node* cur = head;
        while (cur != NULL) {
            fprintf(outFile, "%s\n", cur->team->name);
            cur = cur->next;
        }
        fprintf(outFile, "\n");

        Queue* q = createQueue();
        TopTeam top8[8];
        int hasTop8 = 0;

        cur = head;
        while (cur != NULL) {
            Match* m = (Match*)malloc(sizeof(Match));
            m->team1 = cur->team;
            cur = cur->next;
            m->team2 = cur->team;
            cur = cur->next;
            enqueue(q, m);
        }

        while (queueSize(q) > 0) {
            fprintf(outFile, "--- ROUND NO:%d\n", round);

            QueueNode* qcur = q->front;
            while (qcur != NULL) {
                fprintf(outFile, "%-33s-  %31s\n",
                    qcur->match->team1->name,
                    qcur->match->team2->name);
                qcur = qcur->next;
            }
            fprintf(outFile, "\n");

            Stack* s = createStack();
            while (q->front != NULL) {
                Match* m = dequeue(q);
                Team* winner;  // se alege castigatorul 
                if (m->team1->score > m->team2->score) {
                    winner = m->team1;
                } else {
                    winner = m->team2;
                }
                for (int i = 0; i < winner->playerCount; i++) { 
                    winner->players[i].points++;
                }
                winner->score += 1.0f;//echipei castigatoare i se mareste scorul cu 1.0
                push(s, winner);
                free(m);
            }

            fprintf(outFile, "WINNERS OF ROUND NO:%d\n", round);

            Stack* tempStack = createStack();
        while (s->top != NULL) { // scot castigatorii din stiva ii afisez si ii mut temporar in tempstack (ca sa nu ii pierd)
        Team* t = pop(s);
        fprintf(outFile, "%-33s -  %.2f\n", t->name, t->score);
        push(tempStack, t);
         }
        while (tempStack->top != NULL) {
            push(s, pop(tempStack));
            }

            int winnersCount = stackSize(s);
            if (winnersCount > 1 || task3 == 1) {
                fprintf(outFile, "\n");
            }

            /* TASK 3 */ // cand raman exact 8 echipa salvez topul si il afisez sortat 
            if (task3 == 1 && winnersCount == 8 && hasTop8 == 0) {
                Stack* copyStack = createStack();
                int index = 0;

                while (s->top != NULL) {
                    Team* t = pop(s);
                    strcpy(top8[index].name, t->name); // scot echipe din stiva si le salvez in top8 (vector)
                    top8[index].score = t->score;
                    index++;
                    push(copyStack, t);
                }

                while (copyStack->top != NULL) {
                    push(s, pop(copyStack));
                }

                free(copyStack);
                qsort(top8, 8, sizeof(TopTeam), compareTopTeams); //sortez echipele si confirm ca am ajuns la 8
                hasTop8 = 1;
            }

            Queue* newQ = createQueue();//creez runda urmatoare 
            while (s->top != NULL) {
                Team* t1 = pop(s);
                if (s->top == NULL) break;
                Team* t2 = pop(s);
                Match* m = (Match*)malloc(sizeof(Match));
                m->team1 = t1;
                m->team2 = t2;
                enqueue(newQ, m);
            }

            free(q);//eliberez coada si creez alta pt runda urmatoare
            q = newQ;
            round++;
        }

        /* TASK 3 */
        if (task3 == 1 && hasTop8 == 1) {
            fprintf(outFile, "TOP 8 TEAMS:\n");
            for (int i = 0; i < 8; i++) {
                fprintf(outFile, "%-33s -  %.2f\n", top8[i].name, top8[i].score);
            }
        }
    }

    fclose(dFile);
    fclose(outFile);
    return 0;
}
