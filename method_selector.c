#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "method_selector.h"

//Used to add a new element to a LL inside a node
static RecordNode* add_record(RecordNode* head, Record rec) {
    RecordNode* newNode;
    if ((newNode = malloc(sizeof(RecordNode))) == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->record = rec;
    newNode->next = NULL;

    if (!head) return newNode;

    RecordNode* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;

    return head;
}

//used to insert a new product into into the bst
TreeNode* insert_bst(TreeNode* root, Record newRecord) {
    if (!root) {
        TreeNode* node = malloc(sizeof(TreeNode));
        if (!node) return NULL;
        node->product_id = newRecord.product_id;
        node->records = NULL;
        node->records = add_record(node->records, newRecord);
        if (!node->records) { 
            free(node); 
            return NULL; 
        }
        node->left = node->right = NULL;
        return node;
    }

    if (newRecord.product_id < root->product_id) {
        root->left = insert_bst(root->left, newRecord);
    } else if (newRecord.product_id > root->product_id) {
        root->right = insert_bst(root->right, newRecord);
    } else {
        RecordNode* rn = add_record(root->records, newRecord);  
        if (rn) root->records = rn;
    }
    return root;
}

//ussed to search the bst for a product
TreeNode* search_bst(TreeNode* root, int product_id) {
    while (root) {
        if (product_id == root->product_id) return root;
        if (product_id < root->product_id) root = root->left;
        else root = root->right;
    }
    return NULL;
}

void inorder(TreeNode* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d ", root->product_id);
    inorder(root->right);
}

int load_data(const char* filename, TreeNode** root_out) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s.\n", filename);
        return -1;
    }

    TreeNode* root = NULL;
    int count = 0;
    Record temp;
    while (1) {
        int ret = fscanf(file, " %d , %d , %d , %f", &temp.product_id, &temp.year, &temp.month, &temp.demand);
        if (ret == EOF) break;
        if (ret != 4) {
            char buf[512];
            if (fgets(buf, sizeof(buf), file) == NULL) break;
            continue;
        }
        TreeNode* newroot = insert_bst(root, temp);
        if (!newroot && !root) {
            fclose(file);
            free_bst(root);
            *root_out = NULL;
            return -1;
        }
        root = newroot;
        count++;
    }
    fclose(file);
    *root_out = root;
    return count;
}

//Good for stable demand 
float moving_average(Record data[], int n, int window) {
     if (n < window || n <= 0 || window <= 0) {
        printf("Not enough data for the specified window size.\n");
        return NAN;
    }

    float sum = 0;
    for (int i = n - window; i < n; i++) {
        sum += data[i].demand;
    }

    float avg = sum / window;
    return avg;
}

//good for increasing or decreasing demand
float linear_regression(Record data[], int n) {
    if (n < 2) {
        printf("Not enough data points for linear regression.\n");
        return NAN;
    }

    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0;

    for (int i = 0; i < n; i++) {
        double x = i + 1;  
        double y = data[i].demand;

        sum_x += x;
        sum_y += y;
        sum_xy += x * y;
        sum_x2 += x * x;
    }

    double m = (n * sum_xy - sum_x * sum_y) / (n * sum_x2 - sum_x * sum_x);
    double c = (sum_y - m * sum_x) / n;

    double next_x = n + 1;
    double predicted_y = m * next_x + c;

    return (float)predicted_y;
}

//good for fluctuating demand
float exponential_smoothing(Record data[], int n, float alpha) {
     if (n < 2) {
        printf("Not enough data for exponential smoothing.\n");
        return NAN;
    }

    if (alpha <= 0 || alpha > 1) {
        printf("Invalid alpha value. Must be between 0 and 1.\n");
        return NAN;
    }

    float S = data[0].demand;  

    for (int i = 1; i < n; i++) {
        S = alpha * data[i].demand + (1 - alpha) * S;
    }

    return S;  
}

int choose_best_algorithm(Record data[], int n) {
    if (n < 3) return 1; 

    float mean = 0, variance = 0;
    for (int i = 0; i < n; i++) mean += data[i].demand;
    mean /= n;
    for (int i = 0; i < n; i++)
        variance += pow(data[i].demand - mean, 2);
    variance /= n;

    int up = 0, down = 0;
    for (int i = 1; i < n; i++) {
        if (data[i].demand > data[i - 1].demand) up++;
        else if (data[i].demand < data[i - 1].demand) down++;
    }
    float consistency = fabs(up - down) / (float)(n - 1);

    if (consistency > 0.6 && variance < 0.6 * mean) 
        return 2; 
    else if (variance < 0.2 * mean)
        return 1; 
    else
        return 3; 
}

void display_prediction(float predicted, int algo_choice) {
    if (isnan(predicted)) {
        printf("Prediction: (not available / insufficient data or numeric error)\n");
        return;
    }
    const char* algo = (algo_choice == 1) ? "Moving Average" :
                       (algo_choice == 2) ? "Linear Regression" :
                       (algo_choice == 3) ? "Exponential Smoothing" : "Unknown";
    printf("Algorithm: %s\nPredicted demand: %.3f\n", algo, predicted);
}

void free_bst(TreeNode* root) {
    if (!root) return;
    free_bst(root->left);
    free_bst(root->right);

    RecordNode* temp = root->records;
    while (temp) {
        RecordNode* del = temp;
        temp = temp->next;
        free(del);
    }
    free(root);
}

