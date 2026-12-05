#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <set>
#include <utility>
#include <vector>

// Compilação
// g++ bellman_held_karp.cpp -o bellman_held_karp -static

// Simulação
// ./gem5 orgb_configs/simulate.py run-benchmark -c orgb_progs/bellman_held_karp

#define GRAPH_SIZE 8

struct BestStep
{
    long long cost;
    int next_vertex;
};

using Memo = std::map<std::pair<int, std::set<int>>, BestStep>;

BestStep find_best_step(const std::vector<std::vector<int>> &graph, int current, const std::set<int> &remaining, Memo &memo)
{
    if (remaining.empty())
        return {graph[current][0], 0};

    const auto key = std::make_pair(current, remaining);
    const auto saved = memo.find(key);

    if (saved != memo.end())
        return saved->second;

    BestStep best{std::numeric_limits<long long>::max(), -1};

    for (int next : remaining)
    {
        std::set<int> remaining_after_next = remaining;
        remaining_after_next.erase(next);

        const BestStep rest = find_best_step(graph, next, remaining_after_next, memo);
        const long long cost = graph[current][next] + rest.cost;
        
        if (cost < best.cost)
            best = {cost, next};
    }

    memo.emplace(key, best);
    return best;
}

std::vector<int> bellman_held_karp(std::vector<std::vector<int>> graph)
{
    Memo memo;
    int current = 0;
    std::vector<int> tour{0};

    std::set<int> remaining;
    for (size_t vertex = 1; vertex < graph.size(); ++vertex)
        remaining.insert((int)vertex);

    while (!remaining.empty())
    {
        const BestStep step = find_best_step(graph, current, remaining, memo);
        current = step.next_vertex;
        tour.push_back(current);
        remaining.erase(current);
    }

    tour.push_back(0);
    return tour;
}

int main()
{
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> graph_values(0, GRAPH_SIZE - 1);

    std::vector<std::vector<int>> graph(GRAPH_SIZE);

    for (auto &row : graph)
        for (int j = 0; j < GRAPH_SIZE; j++)
            row.push_back(graph_values(rng));

    const std::vector<int> tour = bellman_held_karp(graph);

    std::uint64_t checksum = 0;
    for (int vertex : tour)
        checksum = checksum * 1000003 + static_cast<std::uint64_t>(vertex);

    std::cout << "Checksum: " << checksum << '\n';

    return 0;
}
