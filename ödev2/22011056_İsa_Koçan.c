#include <stdio.h>
#include <stdlib.h>

/*
 * Struct: Server
 * @brief Represents a single server with its properties used in the placement algorithm.
 */
typedef struct {
    int id;              /* Unique identifier for the server */
    double power;        /* Power consumption of the server (Pi) */
    double heat;         /* Heat generation of the server (Hi) */
    int assignedRackIdx; /* Index of the rack where the server is placed (-1 if not assigned) */
} Server;

/*
 * Struct: Rack
 * @brief Represents a cabinet (rack) holding servers and tracking dynamic resource usage.
 */
typedef struct {
    int id;                /* Unique identifier for the rack */
    double capacityLimit;  /* Maximum power capacity limit (C) */
    double currentPower;   /* Currently used power in the rack */
    double currentHeat;    /* Currently generated total heat in the rack */
} Rack;

/*
 * @brief Checks if placing a specific server in a target rack causes any conflict with existing servers.
 *
 * @param sIndex Index of the server currently being considered for placement.
 * @param rIndex Index of the target rack where the server is being tested.
 * @param servers Array pointer containing all server data.
 * @param serverCount Total number of servers in the system.
 * @param conflictMatrix 2D array pointer representing the conflict graph (adjacency matrix).
 *
 * @return Returns 1 if there is a conflict (cannot place), 0 if it is safe to place.
 */
int hasConflict(int sIndex, int rIndex, Server* servers, int serverCount, int** conflictMatrix) {
    int i;
    
    /* Iterate through all servers to check for conflicts within the same rack */
    for (i = 0; i < serverCount; i++) {
        /* Check only servers that are already assigned to the target rack (rIndex) */
        if (servers[i].assignedRackIdx == rIndex) {
            /* If there is a defined conflict edge between the current server and an existing one */
            if (conflictMatrix[sIndex][i] == 1) {
                return 1; /* Conflict detected */
            }
        }
    }
    return 0; /* No conflict found */
}

/*
 * @brief Validates the final state of all racks to ensure the cooling efficiency ratio is within the threshold.
 *
 * @param racks Array pointer containing all rack data.
 * @param rackCount Total number of racks available.
 * @param kThreshold The maximum allowed Heat/Power ratio (K).
 *
 * @return Returns 1 if all racks satisfy the cooling constraint, 0 otherwise.
 */
int checkAllRacksHeat(Rack* racks, int rackCount, double kThreshold) {
    int j;
    double ratio;

    for (j = 0; j < rackCount; j++) {
        /* Only check racks that contain at least one server (power > 0) */
        if (racks[j].currentPower > 0) {
            ratio = racks[j].currentHeat / racks[j].currentPower;
            
            /* If the calculated ratio exceeds K, the solution is invalid */
            if (ratio > kThreshold) {
                return 0; 
            }
        }
    }
    return 1; /* All racks are within valid limits */
}

/*
 * @brief Prints the successfully found server placement configuration to the standard output.
 *
 * @param servers Array pointer containing all server data.
 * @param racks Array pointer containing all rack data.
 * @param serverCount Total number of servers.
 * @param rackCount Total number of racks.
 *
 * @return
 */
void printSolution(Server* servers, Rack* racks, int serverCount, int rackCount) {
    int j, i;
    double ratio;

    printf("\n--- COZUM BULUNDU ---\n");
    for (j = 0; j < rackCount; j++) {
        /* Avoid division by zero for empty racks */
        if (racks[j].currentPower > 0)
            ratio = racks[j].currentHeat / racks[j].currentPower;
        else
            ratio = 0.0;

        printf("Kabin %d [Guc: %.0f/%.0f, Isi Orani: %.2f]: { ", 
               j + 1, racks[j].currentPower, racks[j].capacityLimit, ratio);
        
        /* List all servers assigned to this specific rack */
        for (i = 0; i < serverCount; i++) {
            if (servers[i].assignedRackIdx == j) {
                printf("S%d ", servers[i].id);
            }
        }
        printf("}\n");
    }
}

/*
 * @brief Recursive function using Backtracking with Branch and Bound logic to place servers.
 *
 * @param sIndex Index of the server to be placed in the current recursive step.
 * @param servers Array of server structures.
 * @param racks Array of rack structures.
 * @param serverCount Total number of servers (N).
 * @param rackCount Total number of racks (M).
 * @param conflicts Conflict adjacency matrix.
 * @param kThreshold Cooling efficiency threshold (K).
 * @param minServerPower The minimum power value among all servers (used for bounding/pruning).
 *
 * @return Returns 1 if a valid complete placement is found, 0 otherwise.
 */
int solveBacktracking(int sIndex, Server* servers, Rack* racks, int serverCount, int rackCount, int** conflicts, double kThreshold, double minServerPower) {
    int j;
    double remainingSpace;
    double potentialRatio;
    int isPruned;

    /* BASE CASE: All servers have been successfully placed */
    if (sIndex == serverCount) {
        /* Final verification: Ensure global cooling constraints are met for all racks */
        if (checkAllRacksHeat(racks, rackCount, kThreshold)) {
            printSolution(servers, racks, serverCount, rackCount);
            return 1; /* Solution found */
        }
        return 0; /* Constraints not met, backtrack */
    }

    /* RECURSIVE STEP: Try to place the current server (sIndex) into each rack */
    for (j = 0; j < rackCount; j++) {
        
        /* 1. Constraint: Check if rack has enough power capacity */
        if (racks[j].currentPower + servers[sIndex].power <= racks[j].capacityLimit) {
            
            /* 2. Constraint: Check for conflicts with existing servers in the rack */
            if (!hasConflict(sIndex, j, servers, serverCount, conflicts)) {
                
                /* APPLY MOVE: Place server in rack j */
                servers[sIndex].assignedRackIdx = j;
                racks[j].currentPower += servers[sIndex].power;
                racks[j].currentHeat += servers[sIndex].heat;

                /* PRUNING / BOUNDING LOGIC */
                isPruned = 0;
                remainingSpace = racks[j].capacityLimit - racks[j].currentPower;
                potentialRatio = racks[j].currentHeat / racks[j].currentPower;

                /* If the remaining space is too small for ANY server (rack is effectively full)
                   AND the heat ratio is already bad (> K), this branch cannot lead to a solution.
                */
                if (remainingSpace <= minServerPower && potentialRatio > kThreshold) {
                    isPruned = 1;
                }

                /* If not pruned, proceed to the next server */
                if (isPruned == 0) {
                    if (solveBacktracking(sIndex + 1, servers, racks, serverCount, rackCount, conflicts, kThreshold, minServerPower)) {
                        return 1; /* Return immediately if solution is found deep in recursion */
                    }
                }

                /* BACKTRACK: Undo the move (remove server from rack) to try next possibility */
                servers[sIndex].assignedRackIdx = -1;
                racks[j].currentPower -= servers[sIndex].power;
                racks[j].currentHeat -= servers[sIndex].heat;
            }
        }
    }

    return 0; /* No valid placement found for this server in any rack */
}

/*
 * @brief Main function to handle file I/O, memory allocation, and algorithm initialization.
 * * @return Returns 0 on success, 1 on file error.
 */
int main() {
    FILE *fp;
    char* fileName = "input.txt"; /* Relative path required by assignment rules */
    int serverCount, rackCount, conflictCount; /* N, M */
    double kThreshold, capacityLimit; /* K, C */
    int i, j, u, v;
    double minServerPower = 99999; /* Used for pruning, initialized to a high value */
    
    /* Dynamic Arrays */
    Server* servers;
    Rack* racks;
    int** conflicts;

    /* Open input file */
    fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Hata: %s dosyasi bulunamadi.\n", fileName);
        return 1;
    }

    /* Read problem parameters: N, M, K, C */
    fscanf(fp, "%d %d %lf %lf", &serverCount, &rackCount, &kThreshold, &capacityLimit);

    /* Dynamic Memory Allocation */
    servers = (Server*) malloc(serverCount * sizeof(Server));
    racks = (Rack*) malloc(rackCount * sizeof(Rack));
    conflicts = (int**) malloc(serverCount * sizeof(int*));
    
    /* Allocate conflict matrix rows */
    for (i = 0; i < serverCount; i++) {
        conflicts[i] = (int*) malloc(serverCount * sizeof(int));
    }

    /* Initialize conflict matrix to 0 */
    for (i = 0; i < serverCount; i++) {
        for (j = 0; j < serverCount; j++) {
            conflicts[i][j] = 0;
        }
    }

    /* Initialize racks */
    for (j = 0; j < rackCount; j++) {
        racks[j].id = j + 1;
        racks[j].capacityLimit = capacityLimit;
        racks[j].currentPower = 0.0;
        racks[j].currentHeat = 0.0;
    }

    /* Read server data and find the minimum power for pruning optimization */
    for (i = 0; i < serverCount; i++) {
        fscanf(fp, "%d %lf %lf", &servers[i].id, &servers[i].power, &servers[i].heat);
        servers[i].assignedRackIdx = -1;
        
        if (servers[i].power < minServerPower) {
            minServerPower = servers[i].power;
        }
    }

    /* Read conflict constraints */
    fscanf(fp, "%d", &conflictCount);
    for (i = 0; i < conflictCount; i++) {
        fscanf(fp, "%d %d", &u, &v);
        /* Ensure indices are within bounds */
        if (u < serverCount && v < serverCount) {
            conflicts[u][v] = 1;
            conflicts[v][u] = 1;
        }
    }

    fclose(fp);

    /* Start the Backtracking Algorithm */
    printf("Veriler okundu (N=%d, M=%d, K=%.2f, C=%.0f, MinP=%d).\n", 
           serverCount, rackCount, kThreshold, capacityLimit, minServerPower);
    printf("Cozum araniyor...\n");

    if (!solveBacktracking(0, servers, racks, serverCount, rackCount, conflicts, kThreshold, minServerPower)) {
        printf("COZUM BULUNAMADI! Verilen kisitlarla yerlesim mumkun degil.\n");
    }

    /* Free dynamically allocated memory */
    free(servers);
    free(racks);
    for (i = 0; i < serverCount; i++) free(conflicts[i]);
    free(conflicts);

    return 0;
}
