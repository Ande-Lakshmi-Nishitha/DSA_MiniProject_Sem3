typedef struct {
    int product_id;
    int year;
    int month;
    float demand;
} Record;

typedef struct RecordNode {
    Record record;
    struct RecordNode* next;
} RecordNode;

typedef struct TreeNode {
    int product_id;
    RecordNode* records;   
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

int load_data(const char* filename, TreeNode** root_out);

float moving_average(Record data[], int n, int window);
float linear_regression(Record data[], int n);
float exponential_smoothing(Record data[], int n, float alpha);

int choose_best_algorithm(Record data[], int n);

void display_prediction(float predicted, int algo_choice);

// BST Functions
TreeNode* insert_bst(TreeNode* root, Record newRecord);
TreeNode* search_bst(TreeNode* root, int product_id);
void inorder(TreeNode* root);
void free_bst(TreeNode* root);