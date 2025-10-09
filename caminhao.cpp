#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <queue> // Biblioteca para usar a fila do BFS

// Aresta e UnionFind continuam iguais
struct Aresta
{
    int u, v, peso;
};

struct UnionFind
{
    std::vector<int> parent;
    UnionFind(int n)
    {
        parent.resize(n);
        std::iota(parent.begin(), parent.end(), 0);
    }
    int find(int i)
    {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j)
    {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j)
        {
            parent[root_j] = root_i;
        }
    }
};

// --- MUDANÇA AQUI: Substituímos DFS por BFS ---
int bfs_gargalo(int origem, int destino, int num_ilhas, const std::vector<std::vector<std::pair<int, int>>> &mst)
{
    if (origem == destino)
        return 0;

    std::queue<std::pair<int, int>> fila;
    fila.push({origem, 100001}); // {nó_atual, capacidade_até_aqui}

    std::vector<bool> visitado(num_ilhas, false);
    visitado[origem] = true;

    while (!fila.empty())
    {
        auto [u, capacidade_caminho] = fila.front();
        fila.pop();

        for (const auto &edge : mst[u])
        {
            int v = edge.first;
            int peso = edge.second;
            if (!visitado[v])
            {
                visitado[v] = true;
                int novo_gargalo = std::min(capacidade_caminho, peso);
                if (v == destino)
                {
                    return novo_gargalo;
                }
                fila.push({v, novo_gargalo});
            }
        }
    }
    return -1; // Não encontrou caminho
}

int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int num_ilhas, num_pontes, num_consultas;
    std::cin >> num_ilhas >> num_pontes >> num_consultas;

    std::vector<Aresta> arestas(num_pontes);
    for (int i = 0; i < num_pontes; ++i)
    {
        std::cin >> arestas[i].u >> arestas[i].v >> arestas[i].peso;
        arestas[i].u--;
        arestas[i].v--;
    }

    std::sort(arestas.begin(), arestas.end(), [](const Aresta &a, const Aresta &b)
              { return a.peso > b.peso; });

    UnionFind uf(num_ilhas);
    std::vector<std::vector<std::pair<int, int>>> mst(num_ilhas);
    for (const auto &aresta : arestas)
    {
        if (uf.find(aresta.u) != uf.find(aresta.v))
        {
            uf.unite(aresta.u, aresta.v);
            mst[aresta.u].push_back({aresta.v, aresta.peso});
            mst[aresta.v].push_back({aresta.u, aresta.peso});
        }
    }

    for (int i = 0; i < num_consultas; ++i)
    {
        int origem, destino;
        std::cin >> origem >> destino;
        origem--;
        destino--;

        // --- MUDANÇA AQUI: Chamando a nova função BFS ---
        int resultado = bfs_gargalo(origem, destino, num_ilhas, mst);
        std::cout << resultado << "\n";
    }

    return 0;
}