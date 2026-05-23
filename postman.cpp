#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <cstdlib>

using namespace std;

const int INF = 1e9; // "бесконечность"

void error_exit(const string& msg) {
    cerr << "Ошибка: " << msg << endl;
    exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]) {
    // Определяем имя входного файла
    string filename;
    if (argc >= 2) {
        filename = argv[1];
    } else {
        cout << "Введите имя входного файла: ";
        cin >> filename;
    }

    ifstream fin(filename);
    if (!fin.is_open())
        error_exit("Не удалось открыть файл '" + filename + "'");

    int n, m;
    if (!(fin >> n >> m))
        error_exit("Неверный формат: ожидались n и m");

    // Матрица кратчайших расстояний
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, INF));
    // Степени вершин (для поиска нечётных перекрёстков)
    vector<int> degree(n + 1, 0);

    for (int i = 1; i <= n; ++i)
        dist[i][i] = 0;

    int total_edges_weight = 0;  // сумма длин всех дорог

    // Чтение дорог
    for (int i = 0; i < m; ++i) {
        int u, v, weight;
        if (!(fin >> u >> v >> weight))
            error_exit("Не хватает записей о дорогах в файле.");
        if (u < 1 || u > n || v < 1 || v > n || weight <= 0)
            error_exit("Некорректная дорога: " + to_string(u) + " " + to_string(v) + " " + to_string(weight));

        // Если между городами несколько дорог, запоминаем самую короткую
        dist[u][v] = min(dist[u][v], weight);
        dist[v][u] = min(dist[v][u], weight);

        degree[u]++;
        degree[v]++;
        total_edges_weight += weight;
    }

    fin.close();

    // Шаг 1: поиск нечётных вершин
    vector<int> odd_nodes;
    for (int i = 1; i <= n; ++i) {
        if (degree[i] % 2 != 0)
            odd_nodes.push_back(i);
    }

    // Если граф уже эйлеров, маршрут равен сумме длин всех дорог
    if (odd_nodes.empty()) {
        cout << "\nГраф является эйлеровым. Нечётных перекрёстков нет.\n";
        cout << "+---------------------------------------+-----------------+\n";
        cout << "| Параметр                              | Значение        |\n";
        cout << "+---------------------------------------+-----------------+\n";
        cout << "| Сумма длин всех дорог                 | " << setw(15) << total_edges_weight << " |\n";
        cout << "| Минимальный маршрут почтальона        | " << setw(15) << total_edges_weight << " |\n";
        cout << "+---------------------------------------+-----------------+\n";
        return 0;
    }

    // Шаг 2: алгоритм Флойда-Уоршелла для кратчайших расстояний между всеми парами
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    // Шаг 3: паросочетание нечётных вершин (ДП по маскам)
    int odd_count = odd_nodes.size();
    int num_masks = 1 << odd_count;
    vector<int> dp(num_masks, INF);
    dp[0] = 0;

    for (int mask = 0; mask < num_masks; ++mask) {
        if (dp[mask] == INF) continue;

        int first_free = -1;
        for (int i = 0; i < odd_count; ++i) {
            if (!(mask & (1 << i))) {
                first_free = i;
                break;
            }
        }
        if (first_free == -1) continue;

        for (int j = first_free + 1; j < odd_count; ++j) {
            if (!(mask & (1 << j))) {
                int next_mask = mask | (1 << first_free) | (1 << j);
                int cost = dist[odd_nodes[first_free]][odd_nodes[j]];
                dp[next_mask] = min(dp[next_mask], dp[mask] + cost);
            }
        }
    }

    int min_matching_cost = dp[num_masks - 1];
    int total_route = total_edges_weight + min_matching_cost;

    // Шаг 4: вывод результатов в виде таблицы
    cout << "\nРезультаты расчёта маршрута почтальона:\n";
    cout << "+---------------------------------------+-----------------+\n";
    cout << "| Параметр                              | Значение        |\n";
    cout << "+---------------------------------------+-----------------+\n";
    cout << "| Количество нечётных перекрёстков      | " << setw(15) << odd_count << " |\n";
    cout << "| Сумма длин всех дорог                 | " << setw(15) << total_edges_weight << " |\n";
    cout << "| Стоимость дублирования путей          | " << setw(15) << min_matching_cost << " |\n";
    cout << "| Итоговый кратчайший маршрут           | " << setw(15) << total_route << " |\n";
    cout << "+---------------------------------------+-----------------+\n";

    // Дополнительно выводим список нечётных вершин
    cout << "\nНечётные перекрёстки (вершины с нечётной степенью): ";
    for (size_t i = 0; i < odd_nodes.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << odd_nodes[i];
    }
    cout << "\n";

    return 0;
}