#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

struct Node {
    int vertex;
    struct Node* next;
};

struct StekUzel {
    int vershina;
    struct StekUzel* sled;
};

void stek_push(struct StekUzel** top, int v)
{
    struct StekUzel* uzel = (struct StekUzel*)malloc(sizeof(struct StekUzel));
    uzel->vershina = v;
    uzel->sled = *top;
    *top = uzel;
}

int stek_pop(struct StekUzel** top)
{
    if (*top == NULL)
        return -1;
    struct StekUzel* temp = *top;
    int v = temp->vershina;
    *top = (*top)->sled;
    free(temp);
    return v;
}

int stek_pust(struct StekUzel* top)
{
    return (top == NULL);
}

void ochistit_stek(struct StekUzel** top)
{
    while (*top != NULL)
    {
        struct StekUzel* temp = *top;
        *top = (*top)->sled;
        free(temp);
    }
}

int** vydelit_matritsu(int n)
{
    int** m = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        m[i] = (int*)calloc(n, sizeof(int));
    return m;
}

void osvobodit_matritsu(int** m, int n)
{
    if (!m)
        return;
    for (int i = 0; i < n; i++)
        free(m[i]);
    free(m);
}

int vvod_shansa(void)
{
    int prob = 0;
    printf("Введите вероятность появления ребра в процентах (0-100): ");
    fflush(stdout);
    if (scanf("%d", &prob) != 1 || prob < 0 || prob > 100)
    {
        if (prob < 0) prob = 0;
        if (prob > 100) prob = 100;
    }
    return prob;
}

void generirovat_graf(int** adj, int n, int prob)
{
    int loop_prob = prob / 4;
    for (int i = 0; i < n; i++)
    {
        adj[i][i] = (rand() % 100 < loop_prob) ? 1 : 0;
        for (int j = i + 1; j < n; j++)
        {
            int edge = (rand() % 100 < prob) ? 1 : 0;
            adj[i][j] = edge;
            adj[j][i] = edge;
        }
    }
}

void vyvesti_matritsu(int** adj, int n)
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

struct Node** postroit_spiski_smezhnosti(int** adj, int n)
{
    struct Node** list = (struct Node**)malloc(n * sizeof(struct Node*));
    for (int i = 0; i < n; i++)
    {
        list[i] = NULL;
        for (int j = n - 1; j >= 0; j--)
        {
            if (adj[i][j] == 1)
            {
                struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
                newNode->vertex = j;
                newNode->next = list[i];
                list[i] = newNode;
            }
        }
    }
    return list;
}

void vyvesti_spiski_smezhnosti(struct Node** list, int n)
{
    printf("Списки смежности графа:\n");
    for (int i = 0; i < n; i++)
    {
        printf("v%d: ", i + 1);
        struct Node* curr = list[i];
        if (curr == NULL) printf("(изолированная)");
        while (curr != NULL)
        {
            printf("-> v%d ", curr->vertex + 1);
            curr = curr->next;
        }
        printf("\n");
    }
}

void osvobodit_spiski_smezhnosti(struct Node** list, int n)
{
    if (!list)
        return;
    for (int i = 0; i < n; i++)
    {
        struct Node* curr = list[i];
        while (curr != NULL)
        {
            struct Node* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    free(list);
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

void dfs_matritsa_rek(int v, int** adj, int n, int* visited, bool print_output)
{
    visited[v] = 1;
    if (print_output)
        printf("v%d ", v + 1);

    for (int i = 0; i < n; i++)
    {
        if (adj[v][i] == 1 && visited[i] == 0)
        {
            dfs_matritsa_rek(i, adj, n, visited, print_output);
        }
    }
}

void dfs_spiski_rek(int v, struct Node** list, int* visited, bool print_output)
{
    visited[v] = 1;
    if (print_output)
        printf("v%d ", v + 1);

    struct Node* curr = list[v];
    while (curr != NULL)
    {
        int to = curr->vertex;
        if (!visited[to])
        {
            dfs_spiski_rek(to, list, visited, print_output);
        }
        curr = curr->next;
    }
}

void dfs_matritsa_iter(int start_v, int** adj, int n, int* visited, bool print_output)
{
    struct StekUzel* top = NULL;
    stek_push(&top, start_v);

    while (!stek_pust(top))
    {
        int v = stek_pop(&top);

        if (!visited[v])
        {
            visited[v] = 1;
            if (print_output)
                printf("v%d ", v + 1);

            for (int i = n - 1; i >= 0; i--)
            {
                if (adj[v][i] == 1 && !visited[i])
                {
                    stek_push(&top, i);
                }
            }
        }
    }
    ochistit_stek(&top);
}

void dfs_spiski_iter(int start_v, struct Node** list, int n, int* visited, bool print_output)
{
    struct StekUzel* top = NULL;
    int* sosedi = (int*)malloc(n * sizeof(int));
    stek_push(&top, start_v);

    while (!stek_pust(top))
    {
        int v = stek_pop(&top);

        if (!visited[v])
        {
            visited[v] = 1;
            if (print_output)
                printf("v%d ", v + 1);

            int k = 0;
            struct Node* curr = list[v];
            while (curr != NULL)
            {
                if (!visited[curr->vertex])
                {
                    sosedi[k++] = curr->vertex;
                }
                curr = curr->next;
            }

            for (int i = k - 1; i >= 0; i--)
            {
                stek_push(&top, sosedi[i]);
            }
        }
    }
    free(sosedi);
    ochistit_stek(&top);
}

void benchmark_dfs()
{
    printf("\nСравнение времени работы DFS:\n");
    printf("| Порядок (N) | матрица+рекурсия | списки+рекурсия | матрица+стек | списки+стек |\n");
    printf("|-------------|------------------|-----------------|--------------|-------------|\n");

    int test_sizes[] = { 100, 300, 600, 1000 };
    for (int s = 0; s < 4; s++)
    {
        int n = test_sizes[s];
        int prob = 50;

        int** adj = vydelit_matritsu(n);
        generirovat_graf(adj, n, prob);
        struct Node** list = postroit_spiski_smezhnosti(adj, n);
        int* visited = (int*)malloc(n * sizeof(int));

        clock_t t0 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) dfs_matritsa_rek(i, adj, n, visited, false);
        clock_t t1 = clock();
        double time_mat_rec = (double)(t1 - t0) / CLOCKS_PER_SEC;

        clock_t t2 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) dfs_spiski_rek(i, list, visited, false);
        clock_t t3 = clock();
        double time_list_rec = (double)(t3 - t2) / CLOCKS_PER_SEC;

        clock_t t4 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) dfs_matritsa_iter(i, adj, n, visited, false);
        clock_t t5 = clock();
        double time_mat_iter = (double)(t5 - t4) / CLOCKS_PER_SEC;

        clock_t t6 = clock();
        memset(visited, 0, n * sizeof(int));
        for (int i = 0; i < n; i++)
            if (!visited[i]) dfs_spiski_iter(i, list, n, visited, false);
        clock_t t7 = clock();
        double time_list_iter = (double)(t7 - t6) / CLOCKS_PER_SEC;

        printf("| N = %-7d | %-16.6f | %-15.6f | %-12.6f | %-11.6f |\n",
            n,
            time_mat_rec,
            time_list_rec,
            time_mat_iter,
            time_list_iter);

        free(visited);
        osvobodit_spiski_smezhnosti(list, n);
        osvobodit_matritsu(adj, n);
    }
}

int main(void)
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand((unsigned int)time(NULL));

    int n = 0;
    int prob = 50;
    int** adj = NULL;
    struct Node** list = NULL;

    while (1)
    {
        int op = 0;
        printf("\nМеню операций (DFS):\n");
        printf("1 - Задать размер, вероятность и сгенерировать граф\n");
        printf("2 - Рекурсивный DFS по матрице смежности\n");
        printf("3 - Рекурсивный DFS по спискам смежности\n");
        printf("4 - Нерекурсивный DFS со стеком (матрица)\n");
        printf("5 - Нерекурсивный DFS со стеком (списки)\n");
        printf("6 - Сравнение времени\n");
        printf("0 - Выход из программы\n");
        printf("Ваш выбор: ");
        fflush(stdout);
        if (scanf("%d", &op) != 1 || op == 0)
            break;

        if (op == 1)
        {
            if (adj != NULL)
            {
                osvobodit_matritsu(adj, n);
                osvobodit_spiski_smezhnosti(list, n);
                adj = NULL;
                list = NULL;
            }

            printf("Введите количество вершин графа (n >= 2): ");
            fflush(stdout);
            if (scanf("%d", &n) != 1 || n < 2)
            {
                printf("Некорректный размер!\n");
                n = 0;
                continue;
            }

            prob = vvod_shansa();

            adj = vydelit_matritsu(n);
            generirovat_graf(adj, n, prob);
            list = postroit_spiski_smezhnosti(adj, n);

            printf("\nСгенерированная матрица смежности:\n");
            vyvesti_matritsu(adj, n);
            printf("\n");
            vyvesti_spiski_smezhnosti(list, n);
        }
        else if (op == 2)
        {
            if (adj == NULL)
            {
                printf("Сначала сгенерируйте граф (пункт 1)!\n");
                continue;
            }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            fflush(stdout);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            LARGE_INTEGER chastota, t1, t2;
            QueryPerformanceFrequency(&chastota);
            QueryPerformanceCounter(&t1);
            printf("Порядок обхода: ");
            dfs_matritsa_rek(start_v - 1, adj, n, visited, true);
            print_isolated_at_end(visited, n);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)chastota.QuadPart;
            printf("\nВремя обхода: %.4f мс\n", ms);
            free(visited);
        }
        else if (op == 3)
        {
            if (adj == NULL)
            {
                printf("Сначала сгенерируйте граф (пункт 1)!\n");
                continue;
            }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            fflush(stdout);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            LARGE_INTEGER chastota, t1, t2;
            QueryPerformanceFrequency(&chastota);
            QueryPerformanceCounter(&t1);
            printf("Порядок обхода: ");
            dfs_spiski_rek(start_v - 1, list, visited, true);
            print_isolated_at_end(visited, n);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)chastota.QuadPart;
            printf("\nВремя обхода: %.4f мс\n", ms);
            free(visited);
        }
        else if (op == 4)
        {
            if (adj == NULL)
            {
                printf("Сначала сгенерируйте граф (пункт 1)!\n");
                continue;
            }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            fflush(stdout);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            LARGE_INTEGER chastota, t1, t2;
            QueryPerformanceFrequency(&chastota);
            QueryPerformanceCounter(&t1);
            printf("Порядок обхода: ");
            dfs_matritsa_iter(start_v - 1, adj, n, visited, true);
            print_isolated_at_end(visited, n);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)chastota.QuadPart;
            printf("\nВремя обхода: %.4f мс\n", ms);
            free(visited);
        }
        else if (op == 5)
        {
            if (adj == NULL)
            {
                printf("Сначала сгенерируйте граф (пункт 1)!\n");
                continue;
            }
            int start_v;
            printf("Введите номер стартовой вершины (от 1 до %d): ", n);
            fflush(stdout);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* visited = (int*)calloc(n, sizeof(int));
            LARGE_INTEGER chastota, t1, t2;
            QueryPerformanceFrequency(&chastota);
            QueryPerformanceCounter(&t1);
            printf("Порядок обхода: ");
            dfs_spiski_iter(start_v - 1, list, n, visited, true);
            print_isolated_at_end(visited, n);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)chastota.QuadPart;
            printf("\nВремя обхода: %.4f мс\n", ms);
            free(visited);
        }
        else if (op == 6)
        {
            benchmark_dfs();
        }
        else
        {
            printf("Неверный пункт меню!\n");
        }
    }

    if (adj != NULL)
    {
        osvobodit_matritsu(adj, n);
        osvobodit_spiski_smezhnosti(list, n);
    }

    return 0;
}
