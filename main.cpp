#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <queue>

struct Node {
    int vertex;
    struct Node* next;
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
    printf("Списки смежности:\n");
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

void print_distances(int* dist, int n, int start_v)
{
    printf("Расстояния от v%d:\n", start_v + 1);
    for (int i = 0; i < n; i++)
    {
        if (dist[i] == -1)
            printf("  до v%d: недостижима\n", i + 1);
        else
            printf("  до v%d: %d\n", i + 1, dist[i]);
    }
}

void print_dist_matrix(int** dist_matrix, int n)
{
    printf("Матрица расстояний:\n");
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
        {
            printf("%-4d", dist_matrix[i][j]);
        }
        printf("\n");
    }
}

void BFSD_matrix(int start_v, int** adj, int n, int* dist, bool verbose)
{
    for (int i = 0; i < n; i++)
        dist[i] = -1;

    std::queue<int> q;
    q.push(start_v);
    dist[start_v] = 0;

    if (verbose)
        printf("Порядок обхода: ");

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        if (verbose)
            printf("v%d ", v + 1);

        for (int i = 0; i < n; i++)
        {
            if (adj[v][i] == 1 && dist[i] == -1)
            {
                q.push(i);
                dist[i] = dist[v] + 1;
            }
        }
    }
    if (verbose) printf("\n");
}

void BFSD_list(int start_v, Node** list, int n, int* dist, bool verbose)
{
    for (int i = 0; i < n; i++)
        dist[i] = -1;

    std::queue<int> q;
    q.push(start_v);
    dist[start_v] = 0;

    if (verbose)
        printf("Порядок обхода: ");

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        if (verbose)
            printf("v%d ", v + 1);

        Node* curr = list[v];
        while (curr != NULL)
        {
            int to = curr->vertex;
            if (dist[to] == -1)
            {
                dist[to] = dist[v] + 1;
                q.push(to);
            }
            curr = curr->next;
        }
    }
    if (verbose) printf("\n");
}

void DFSD_matrix_rec(int v, int cur_dist, int** adj, int n, int* dist)
{
    dist[v] = cur_dist;

    for (int i = 0; i < n; i++)
    {
        if (adj[v][i] == 1)
        {
            if (dist[i] == -1 || cur_dist + 1 < dist[i])
            {
                DFSD_matrix_rec(i, cur_dist + 1, adj, n, dist);
            }
        }
    }
}

void DFSD_matrix(int start_v, int** adj, int n, int* dist)
{
    for (int i = 0; i < n; i++)
        dist[i] = -1;

    DFSD_matrix_rec(start_v, 0, adj, n, dist);
}

void DFSD_list_rec(int v, int cur_dist, Node** list, int* dist)
{
    dist[v] = cur_dist;

    Node* curr = list[v];
    while (curr != NULL)
    {
        int to = curr->vertex;
        if (dist[to] == -1 || cur_dist + 1 < dist[to])
        {
            DFSD_list_rec(to, cur_dist + 1, list, dist);
        }
        curr = curr->next;
    }
}

void DFSD_list(int start_v, Node** list, int n, int* dist)
{
    for (int i = 0; i < n; i++)
        dist[i] = -1;

    DFSD_list_rec(start_v, 0, list, dist);
}

void build_dist_matrix_bfs(int** adj, int n, int** dist_matrix)
{
    for (int src = 0; src < n; src++)
        BFSD_matrix(src, adj, n, dist_matrix[src], false);
}

void build_dist_matrix_dfs(int** adj, int n, int** dist_matrix)
{
    for (int src = 0; src < n; src++)
        DFSD_matrix(src, adj, n, dist_matrix[src]);
}

void build_dist_matrix_bfs_list(Node** list, int n, int** dist_matrix)
{
    for (int src = 0; src < n; src++)
        BFSD_list(src, list, n, dist_matrix[src], false);
}

void build_dist_matrix_dfs_list(Node** list, int n, int** dist_matrix)
{
    for (int src = 0; src < n; src++)
        DFSD_list(src, list, n, dist_matrix[src]);
}

void benchmark_distances()
{
    LARGE_INTEGER freq, t1, t2;
    QueryPerformanceFrequency(&freq);

    printf("\nСравнение времени работы (мс):\n");
    printf("| N    | BFSD (матрица) | BFSD (списки) | DFSD (матрица) | DFSD (списки) |\n");
    printf("|------|----------------|---------------|----------------|---------------|\n");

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
                int e = (rand() % 100 < 20) ? 1 : 0;
                adj[i][j] = e;
                adj[j][i] = e;
            }
        }

        Node** list = build_adj_list(adj, n);
        int* dist = (int*)malloc(n * sizeof(int));

        QueryPerformanceCounter(&t1);
        BFSD_matrix(0, adj, n, dist, false);
        QueryPerformanceCounter(&t2);
        double t_bfsd_m = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;

        QueryPerformanceCounter(&t1);
        BFSD_list(0, list, n, dist, false);
        QueryPerformanceCounter(&t2);
        double t_bfsd_l = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;

        QueryPerformanceCounter(&t1);
        DFSD_matrix(0, adj, n, dist);
        QueryPerformanceCounter(&t2);
        double t_dfsd_m = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;

        QueryPerformanceCounter(&t1);
        DFSD_list(0, list, n, dist);
        QueryPerformanceCounter(&t2);
        double t_dfsd_l = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;

        printf("| %-4d | %-14.4f | %-13.4f | %-14.4f | %-13.4f |\n",
            n, t_bfsd_m, t_bfsd_l, t_dfsd_m, t_dfsd_l);

        free(dist);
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

    LARGE_INTEGER freq, t1, t2;
    QueryPerformanceFrequency(&freq);

    while (1)
    {
        int op = 0;
        printf("\nМеню:\n");
        printf("1 - Сгенерировать граф\n");
        printf("2 - BFSD по матрице (матрица расстояний)\n");
        printf("3 - BFSD по спискам\n");
        printf("4 - DFSD по матрице (матрица расстояний)\n");
        printf("5 - DFSD по спискам\n");
        printf("6 - Сравнение времени\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");
        fflush(stdout);
        if (scanf("%d", &op) != 1 || op == 0)
            break;

        if (op == 1)
        {
            if (adj != NULL)
            {
                for (int i = 0; i < n; i++) free(adj[i]);
                free(adj);
                free_adj_list(list, n);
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

            adj = (int**)malloc(n * sizeof(int*));
            for (int i = 0; i < n; i++)
                adj[i] = (int*)malloc(n * sizeof(int));

            generate_adj_matrix(adj, n);
            list = build_adj_list(adj, n);

            printf("\nМатрица смежности:\n");
            print_adj_matrix(adj, n);
            printf("\n");
            print_adj_list(list, n);
        }
        else if (op == 2)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }

            int** dist_matrix = (int**)malloc(n * sizeof(int*));
            for (int i = 0; i < n; i++)
                dist_matrix[i] = (int*)malloc(n * sizeof(int));

            QueryPerformanceCounter(&t1);
            build_dist_matrix_bfs(adj, n, dist_matrix);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;

            print_dist_matrix(dist_matrix, n);
            printf("Время работы: %.4f мс\n", ms);

            for (int i = 0; i < n; i++) free(dist_matrix[i]);
            free(dist_matrix);
        }
        else if (op == 3)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }
            int start_v;
            printf("Стартовая вершина (от 1 до %d): ", n);
            fflush(stdout);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* dist = (int*)malloc(n * sizeof(int));
            QueryPerformanceCounter(&t1);
            BFSD_list(start_v - 1, list, n, dist, true);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;
            print_distances(dist, n, start_v - 1);
            printf("Время работы: %.4f мс\n", ms);
            free(dist);
        }
        else if (op == 4)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }

            int** dist_matrix = (int**)malloc(n * sizeof(int*));
            for (int i = 0; i < n; i++)
                dist_matrix[i] = (int*)malloc(n * sizeof(int));

            QueryPerformanceCounter(&t1);
            build_dist_matrix_dfs(adj, n, dist_matrix);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;

            print_dist_matrix(dist_matrix, n);
            printf("Время работы: %.4f мс\n", ms);

            for (int i = 0; i < n; i++) free(dist_matrix[i]);
            free(dist_matrix);
        }
        else if (op == 5)
        {
            if (adj == NULL) { printf("Сначала сгенерируйте граф (пункт 1)!\n"); continue; }
            int start_v;
            printf("Стартовая вершина (от 1 до %d): ", n);
            fflush(stdout);
            if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n)
            {
                printf("Некорректный номер вершины!\n");
                continue;
            }
            int* dist = (int*)malloc(n * sizeof(int));
            QueryPerformanceCounter(&t1);
            DFSD_list(start_v - 1, list, n, dist);
            QueryPerformanceCounter(&t2);
            double ms = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / (double)freq.QuadPart;
            print_distances(dist, n, start_v - 1);
            printf("Время работы: %.4f мс\n", ms);
            free(dist);
        }
        else if (op == 6)
        {
            benchmark_distances();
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
