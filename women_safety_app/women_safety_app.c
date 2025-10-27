#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LEN 50
#define MAX_COMPLAINTS 100

// ----------- Queue for complaints ------------
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char complaint[200];
    char location[MAX_NAME_LEN];
} Complaint;

typedef struct {
    Complaint data[MAX_COMPLAINTS];
    int front, rear, count;
} Queue;

Queue complaintQueue = {.front = 0, .rear = -1, .count = 0};

// ----------- Graph for location connections ------------
typedef struct {
    char name[MAX_NAME_LEN];
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int adjMatrix[MAX_LOCATIONS][MAX_LOCATIONS];
    int count;
} Graph;

Graph graph = {.count = 0};

// ----------- Queue functions ------------
void enqueueComplaint() {
    if (complaintQueue.count == MAX_COMPLAINTS) {
        printf("Queue full!\n");
        return;
    }

    Complaint c;
    c.id = complaintQueue.count + 1;
    printf("Enter name: ");
    scanf(" %[^\n]", c.name);
    printf("Enter location: ");
    scanf(" %[^\n]", c.location);
    printf("Enter complaint: ");
    scanf(" %[^\n]", c.complaint);

    complaintQueue.rear = (complaintQueue.rear + 1) % MAX_COMPLAINTS;
    complaintQueue.data[complaintQueue.rear] = c;
    complaintQueue.count++;

    printf("Complaint added successfully.\n");
}

void serveNextComplaint() {
    if (complaintQueue.count == 0) {
        printf("No complaints to serve.\n");
        return;
    }

    Complaint c = complaintQueue.data[complaintQueue.front];
    printf("\n--- Serving Complaint ID #%d ---\n", c.id);
    printf("Name: %s\n", c.name);
    printf("Location: %s\n", c.location);
    printf("Complaint: %s\n", c.complaint);
    printf("---------------------------------\n");

    complaintQueue.front = (complaintQueue.front + 1) % MAX_COMPLAINTS;
    complaintQueue.count--;
}

void viewAllComplaints() {
    if (complaintQueue.count == 0) {
        printf("No complaints.\n");
        return;
    }

    printf("\n--- Complaint Queue ---\n");
    for (int i = 0; i < complaintQueue.count; i++) {
        int idx = (complaintQueue.front + i) % MAX_COMPLAINTS;
        Complaint c = complaintQueue.data[idx];
        printf("[%d] %s (%s): %s\n", c.id, c.name, c.location, c.complaint);
    }
    printf("-----------------------\n");
}

// ----------- Graph functions ------------
void addLocation() {
    if (graph.count == MAX_LOCATIONS) {
        printf("Max locations reached.\n");
        return;
    }
    printf("Enter location name: ");
    scanf(" %[^\n]", graph.locations[graph.count].name);
    graph.count++;
    printf("Location added successfully.\n");
}

void addConnection() {
    int a, b;
    printf("Enter location index A: ");
    scanf("%d", &a);
    printf("Enter location index B: ");
    scanf("%d", &b);
    if (a >= graph.count || b >= graph.count || a == b) {
        printf("Invalid index.\n");
        return;
    }
    graph.adjMatrix[a][b] = 1;
    graph.adjMatrix[b][a] = 1;
    printf("Connection added between %s and %s.\n",
           graph.locations[a].name, graph.locations[b].name);
}

void displayGraph() {
    printf("\n=== Location Graph (Visual) ===\n\n");
    for (int i = 0; i < graph.count; i++) {
        printf("[%d: %s]", i, graph.locations[i].name);
        int adjCount = 0;
        for (int j = 0; j < graph.count; j++) {
            if (graph.adjMatrix[i][j]) {
                if (adjCount == 0)
                    printf(" --- ");
                else
                    printf(", ");
                printf("[%d: %s]", j, graph.locations[j].name);
                adjCount++;
            }
        }
        printf("\n");
    }
}

// ----------- Export Graph to Graphviz DOT file ------------
void exportGraphToDOT() {
    FILE *f = fopen("graph.dot", "w");
    if (!f) {
        printf("Error: Cannot create graph.dot\n");
        return;
    }

    fprintf(f, "graph G {\n");
    for (int i = 0; i < graph.count; i++) {
        fprintf(f, "    %d [label=\"%s\"];\n", i, graph.locations[i].name);
    }

    for (int i = 0; i < graph.count; i++) {
        for (int j = i + 1; j < graph.count; j++) {
            if (graph.adjMatrix[i][j]) {
                fprintf(f, "    %d -- %d;\n", i, j);
            }
        }
    }

    fprintf(f, "}\n");
    fclose(f);

    printf("✅ Graph exported to graph.dot\n");
    printf("👉 Run: dot -Tpng graph.dot -o graph.png\n");
    printf("👉 Then: open graph.png\n");
}

// ----------- Menu system ------------
void showMenu() {
    printf("\n=== Women Safety App ===\n");
    printf("1 - Add complaint\n");
    printf("2 - Serve next complaint\n");
    printf("3 - View all complaints\n");
    printf("4 - Add location\n");
    printf("5 - Add connection between locations\n");
    printf("6 - Display location graph (ASCII)\n");
    printf("7 - Export visual graph (Graphviz)\n");
    printf("99 - Exit\n");
}

int main() {
    int cmd;
    printf("=== Women Safety App (Queue + Graph) ===\n");
    while (1) {
        showMenu();
        printf("Enter command: ");
        scanf("%d", &cmd);
        switch (cmd) {
            case 1: enqueueComplaint(); break;
            case 2: serveNextComplaint(); break;
            case 3: viewAllComplaints(); break;
            case 4: addLocation(); break;
            case 5: addConnection(); break;
            case 6: displayGraph(); break;
            case 7: exportGraphToDOT(); break;
            case 99: printf("Exiting. Stay safe!\n"); return 0;
            default: printf("Invalid command.\n");
        }
    }
}

