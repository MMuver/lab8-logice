#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <string.h>
#include <queue>

struct Node {
    int vertex;
    struct Node* next;
};

struct QueueNode {
    int data;
    struct QueueNode* next;
};

struct CustomQueue {
    QueueNode* front_node;
    QueueNode* rear_node;

    void init() {
        front_node = NULL;
        rear_node = NULL;
    }

    bool empty() {
        return front_node == NULL;
    }

    void push(int val) {
        QueueNode* temp = (QueueNode*)malloc(sizeof(QueueNode));
        temp->data = val;
        temp->next = NULL;
        if (rear_node == NULL) {
            front_node = rear_node = temp;
        }
        else {
            rear_node->next = temp;
            rear_node = temp;
        }
    }

    int front() {
        if (front_node != NULL)
            return front_node->data;
        return -1;
    }

    void pop() {
        if (front_node == NULL) return;
        QueueNode* temp = front_node;
        front_node = front_node->next;
        if (front_node == NULL)
            rear_node = NULL;
        free(temp);
    }

    void clear() {
        while (!empty()) {
            pop();
        }
    }
};

void generate_adj_matrix(int** adj, int n)
{
    for (int i = 0; i < n; i++)
    {
        adj[i][i] = 0;
        for (int j = i + 1; j < n; j++)
        {
            int edge = rand() % 2;
            adj[i][j] = edge;
            adj[j][i] = edge;
        }
    }
}

void print_adj_matrix(int** adj, int n)
{
    printf("     ");
    for (int j = 0; j < n; j++)
        printf("v%-3d", j + 1);
    printf("\n    +");
    for (int j = 0; j < n; j++)
        printf("----");
    printf("\n");

    for (int i = 0; i < n; i++)
    {
        printf("v%-2d | ", i + 1);
        for (int j = 0; j < n; j++)
            printf("%-4d", adj[i][j]);
        printf("\n");
    }
}

Node** build_adj_list(int** adj, int n)
{
    Node** list = (Node**)malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++)
    {
        list[i] = NULL;
        for (int j = n - 1; j >= 0; j--)
        {
            if (adj[i][j] == 1)
            {
                Node* temp = (Node*)malloc(sizeof(Node));
                temp->vertex = j;
                temp->next = list[i];
                list[i] = temp;
            }
        }
    }
    return list;
}

void print_adj_list(Node** list, int n)
{
    printf("Списки смежности графа:\n");
    for (int i = 0; i < n; i++)
    {
        printf("v%d: ", i + 1);
        Node* curr = list[i];
        if (curr == NULL) printf("(изолированная)");
        while (curr != NULL)
        {
            printf("-> v%d ", curr->vertex + 1);
            curr = curr->next;
        }
        printf("\n");
    }
}

void free_adj_list(Node** list, int n)
{
    for (int i = 0; i < n; i++)
    {
        Node* curr = list[i];
        while (curr != NULL)
        {
            Node* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    free(list);
}

void BFS_std_matrix(int start_v, int** adj, int n, int* visited, bool print_output)
{
    std::queue<int> q;
    visited[start_v] = 1;
    q.push(start_v);

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        if (print_output)
            printf("v%d ", v + 1);

        for (int i = 0; i < n; i++)
        {
            if (adj[v][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                q.push(i);
            }
        }
    }
}

void BFS_list(int start_v, Node** list, int* visited, bool print_output)
{
    std::queue<int> q;
    visited[start_v] = 1;
    q.push(start_v);

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        if (print_output)
            printf("v%d ", v + 1);

        Node* curr = list[v];
        while (curr != NULL)
        {
            int to = curr->vertex;
            if (!visited[to])
            {
                visited[to] = 1;
                q.push(to);
            }
            curr = curr->next;
        }
    }
}

void BFS_custom_matrix(int start_v, int** adj, int n, int* visited, bool print_output)
{
    CustomQueue q;
    q.init();
    visited[start_v] = 1;
    q.push(start_v);

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        if (print_output)
            printf("v%d ", v + 1);

        for (int i = 0; i < n; i++)
        {
            if (adj[v][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                q.push(i);
            }
        }
    }
    q.clear();
}

void BFS_custom_list(int start_v, Node** list, int* visited, bool print_output)
{
    CustomQueue q;
    q.init();
    visited[start_v] = 1;
    q.push(start_v);

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        if (print_output)
            printf("v%d ", v + 1);

        Node* curr = list[v];
        while (curr != NULL)
        {
            int to = curr->vertex;
            if (!visited[to])
            {
                visited[to] = 1;
                q.push(to);
            }
            curr = curr->next;
        }
    }
    q.clear();
}

void print_isolated_at_end(int* visited, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            printf("v%d ", i + 1);
            visited[i] = 1;
        }
    }
}

void benchmark_bfs()
{
    printf("\nСравнение времени работы BFS:\n");
    printf("| Порядок (N) | std::queue+матрица | std::queue+списки | CustomQueue+матрица | CustomQueue+списки |\n");
    printf("|-------------|--------------------|-------------------|---------------------|--------------------|\n");

    int test_sizes[] = { 100, 300, 600, 1000 };
    for (int s = 0; s < 4; s++)
    {
        int n = test_sizes[s];

        int* data = (int*)malloc((size_t)n * n * sizeof(int));
        int** adj = (int**)malloc(n * sizeof(int*));
        for (int i = 0; i < n; i++)
            adj[i] = data + i * n;

        for (int i = 0; i < n; i++)
        {
            adj[i][i] = 0;
            for (int j = i + 1; j < n; j++)
            {
                int e = rand() % 2;
                adj[i][j] = e;
                adj[j][i] = e;
            }
        }

        Node** list = build_adj_list(adj, n);
        int* visited = (int*)malloc(n * sizeof(int));

        clock_t t0 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) BFS_std_matrix(i, adj, n, visited, false);
        clock_t t1 = clock();
        double time_std_matrix = (double)(t1 - t0) / CLOCKS_PER_SEC;

        clock_t t2 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) BFS_list(i, list, visited, false);
        clock_t t3 = clock();
        double time_std_list = (double)(t3 - t2) / CLOCKS_PER_SEC;

        clock_t t4 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) BFS_custom_matrix(i, adj, n, visited, false);
        clock_t t5 = clock();
        double time_custom_matrix = (double)(t5 - t4) / CLOCKS_PER_SEC;

        clock_t t6 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) BFS_custom_list(i, list, visited, false);
        clock_t t7 = clock();
        double time_custom_list = (double)(t7 - t6) / CLOCKS_PER_SEC;

        printf("| N = %-7d | %-18.6f | %-17.6f | %-19.6f | %-18.6f |\n",
            n,
            time_std_matrix,
            time_std_list,
            time_custom_matrix,
            time_custom_list);

        free(visited);
        free_adj_list(list, n);
        free(adj);
        free(data);
    }
}

int main(void)
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand((unsigned int)time(NULL));

    int n = 0;
    int** adj = NULL;
    Node** list = NULL;

    while (1)
    {
        int op = 0;
        printf("\nМеню:\n");
        printf("1 - Сгенерировать граф\n");
        printf("2 - BFS по матрице (std::queue)\n");
        printf("3 - BFS по спискам (std::queue)\n");
        printf("4 - BFS по матрице (своя очередь)\n");
        printf("5 - BFS по спискам (своя очередь)\n");
        printf("6 - Сравнение времени\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &op) != 1 || op == 0)
            break;

        if (op == 1)
        {
            if (adj != NULL)
            {
                for (int i = 0; i < n; i++) free(adj[i]);
                free(adj);
                free_adj_list(list, n);
                adj = NULL; list = NULL;
            }

            printf("Введите количество вершин графа (n >= 2): ");
            if (scanf("%d", &n) != 1 || n < 2)
            {
                printf("Некорректный размер!\n");
                n = 0;
                continue;
            }

            adj = (int**)malloc(n * sizeof(int*));
            for (int i = 0; i < n; i++)
                adj[i] = (int*)malloc(n * sizeof(int));

            generate_adj_matrix(adj, n);
            list = build_adj_list(adj, n);

            printf("\nСгенерированная матрица смежности:\n");
            print_adj_matrix(adj, n);
            printf("\n");
            print_adj_list(list, n);
        }
        else if (op == 2)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            printf("Порядок обхода: ");
            BFS_std_matrix(start_v - 1, adj, n, visited, true);
            print_isolated_at_end(visited, n);
            printf("\n");
            free(visited);
        }
        else if (op == 3)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            printf("Порядок обхода: ");
            BFS_list(start_v - 1, list, visited, true);
            print_isolated_at_end(visited, n);
            printf("\n");
            free(visited);
        }
        else if (op == 4)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            printf("Порядок обхода: ");
            BFS_custom_matrix(start_v - 1, adj, n, visited, true);
            print_isolated_at_end(visited, n);
            printf("\n");
            free(visited);
        }
        else if (op == 5)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            printf("Порядок обхода: ");
            BFS_custom_list(start_v - 1, list, visited, true);
            print_isolated_at_end(visited, n);
            printf("\n");
            free(visited);
        }
        else if (op == 6)
        {
            benchmark_bfs();
        }
        else
        {
            printf("Неверный пункт меню!\n");
        }
    }

    if (adj != NULL)
    {
        for (int i = 0; i < n; i++) free(adj[i]);
        free(adj);
        free_adj_list(list, n);
    }

    return 0;
}
