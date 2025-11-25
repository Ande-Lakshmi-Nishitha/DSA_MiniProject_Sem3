#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "method_selector.h"

int main() {
    const char filename[] = "demand_data.csv";
    TreeNode* root = NULL;
    
    int total = load_data(filename, &root);

    if (total < 0) return 1;
    
    while(1) {
        int pid;
        printf("The available product ids are:\n");
        inorder(root);
        printf("\nEnter Product ID to analyze, or enter 0 to quit: ");
        int retval = scanf("%d", &pid);

        if(retval == 0) {
            printf("Invalid Input.\n");
            continue;
        }

        if (pid == 0) {
            printf("Exiting now.\n");
            free_bst(root);
            return 0;
        }

        TreeNode* productNode = search_bst(root, pid);
        if (!productNode) {
            printf("Product not found.\n");
            continue;
        }

        Record filtered[total];
        int n = 0;
        RecordNode* r = productNode->records;
        while (r) {
            filtered[n++] = r->record;
            r = r->next;
        }

        int mode;
        printf("Select mode: 1) Manual algorithm  2) Auto-select\nChoice: ");
        scanf("%d", &mode);

        int algo = 0;
        if (mode == 1) {
            printf("Algorithms:\n 1 - Moving Average (for demand that is relatively stable)\n 2 - Linear Regression{for increasing or decreasing demand)\n 3 - Exponential Smoothing (for seasonal/fluctuating demand)\nChoose algorithm: ");
            scanf("%d", &algo);
            if (algo != 1 && algo != 2 && algo != 3) {
                printf("Invalid Choice, defaulting to auto choice.\n");
                algo = choose_best_algorithm(filtered, n);
            }
        } else if (mode == 2) {
            algo = choose_best_algorithm(filtered, n);
        } else {
            printf("Invalid Choice, defaulting to auto choice.\n");
            algo = choose_best_algorithm(filtered, n);
        }
        printf("Selected Algorithm: %d\n", algo);

        float prediction = 0;
        switch (algo) {
            case 1: prediction = moving_average(filtered, n, 3); break;
            case 2: prediction = linear_regression(filtered, n); break;
            case 3: prediction = exponential_smoothing(filtered, n, 0.4); break;
        }

        display_prediction(prediction, algo);
    }
}

