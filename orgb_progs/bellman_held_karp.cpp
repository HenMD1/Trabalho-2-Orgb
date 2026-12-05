#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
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

std::vector<int> bellman_held_karp(std::vector<std::vector<int>> graph)
{
    const std::size_t vertex_count = graph.size();
    if (vertex_count <= 1)
        return {0, 0};
    if (vertex_count > std::numeric_limits<std::size_t>::digits)
        throw std::length_error("Too many vertices for the Held-Karp bitmask");

    const std::size_t mask_count = std::size_t{1} << (vertex_count - 1);
    const std::size_t full_mask = mask_count - 1;
    std::vector<BestStep> table;
    if (mask_count > table.max_size() / vertex_count)
        throw std::length_error("Held-Karp table is too large");
    table.resize(mask_count * vertex_count);

    // Com a máscara vazia, basta voltar do vértice atual ao vértice 0.
    for (std::size_t vertex = 0; vertex < vertex_count; ++vertex)
        table[vertex] = {graph[vertex][0], 0};

    // Remover um bit sempre leva a uma máscara menor, já calculada.
    for (std::size_t mask = 1; mask < mask_count; ++mask)
    {
        // O vértice 0 só inicia o percurso com todos os outros ainda por visitar.
        const std::size_t first_vertex = mask == full_mask ? 0 : 1;
        for (std::size_t current = first_vertex; current < vertex_count; ++current)
        {
            if (current != 0 && (mask & (std::size_t{1} << (current - 1))) != 0)
                continue;

            BestStep best{std::numeric_limits<long long>::max(), -1};
            for (std::size_t next = 1; next < vertex_count; ++next)
            {
                const std::size_t bit = std::size_t{1} << (next - 1);
                if ((mask & bit) == 0)
                    continue;

                const BestStep &rest = table[(mask ^ bit) * vertex_count + next];
                const long long cost = graph[current][next] + rest.cost;
                if (cost < best.cost)
                    best = {cost, static_cast<int>(next)};
            }

            table[mask * vertex_count + current] = best;
        }
    }

    std::vector<int> tour{0};
    std::size_t current = 0;
    std::size_t mask = full_mask;
    while (mask != 0)
    {
        const int next = table[mask * vertex_count + current].next_vertex;
        tour.push_back(next);
        current = static_cast<std::size_t>(next);
        mask ^= std::size_t{1} << (current - 1);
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
