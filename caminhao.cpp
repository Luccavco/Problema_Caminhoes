#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <queue>

// As estruturas Aresta e UnionFind continuam as mesmas
struct Aresta { int u, v, peso; };
struct UnionFind {
    std::vector<int> parent;
    UnionFind(int n) { parent.resize(n); std::iota(parent.begin(), parent.end(), 0); }
    int find(int i) { if (parent[i] == i) return i; return parent[i] = find(parent[i]); }
    void unite(int i, int j) { int root_i = find(i); int root_j = find(j); if (root_i != root_j) parent[root_j] = root_i; }
};

int bfs_gargalo(int origem, int destino, int num_ilhas, const std::vector<std::vector<std::pair<int, int>>>& mst) {
    if (origem == destino) return 0;
    std::queue<std::pair<int, int>> fila;
    fila.push({origem, 100001});
    std::vector<bool> visitado(num_ilhas, false);
    visitado[origem] = true;
    while (!fila.empty()) {
        auto [u, capacidade_caminho] = fila.front();
        fila.pop();
        for (const auto& edge : mst[u]) {
            int v = edge.first;
            int peso = edge.second;
            if (!visitado[v]) {
                visitado[v] = true;
                int novo_gargalo = std::min(capacidade_caminho, peso);
                if (v == destino) return novo_gargalo;
                fila.push({v, novo_gargalo});
            }
        }
    }
    return -1;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int num_ilhas, num_pontes, num_consultas;
    if (!(std::cin >> num_ilhas >> num_pontes >> num_consultas)) {
        std::cerr << "Erro: Falha ao ler a primeira linha (I, P, S).\n";
        return 1;
    }
    // --- DEBUG PRINT ---
    std::cerr << "INFO: Lendo " << num_ilhas << " ilhas, " << num_pontes << " pontes, " << num_consultas << " consultas.\n";

    std::vector<Aresta> arestas(num_pontes);
    for (int i = 0; i < num_pontes; ++i) {
        // --- DEBUG PRINT ---
        if (i > 0 && i % 5000 == 0) {
            std::cerr << "INFO: Lendo ponte #" << i << "...\n";
        }
        if (!(std::cin >> arestas[i].u >> arestas[i].v >> arestas[i].peso)) {
            std::cerr << "ERRO: Falha ao ler a linha da ponte #" << i + 1 << ". Verifique o arquivo de entrada.\n";
            return 1;
        }
        // --- CHECAGEM DE VALIDADE ---
        if (arestas[i].u > num_ilhas || arestas[i].v > num_ilhas || arestas[i].u < 1 || arestas[i].v < 1) {
            std::cerr << "ERRO: Nó inválido na linha da ponte #" << i + 1 << ". Nó U=" << arestas[i].u << ", Nó V=" << arestas[i].v << "\n";
            return 1;
        }
        arestas[i].u--;
        arestas[i].v--;
    }
    std::cerr << "INFO: Leitura de todas as pontes concluída.\n";

    std::sort(arestas.begin(), arestas.end(), [](const Aresta& a, const Aresta& b) { return a.peso > b.peso; });
    std::cerr << "INFO: Ordenação concluída.\n";
    
    UnionFind uf(num_ilhas);
    std::vector<std::vector<std::pair<int, int>>> mst(num_ilhas);
    for (const auto& aresta : arestas) {
        if (uf.find(aresta.u) != uf.find(aresta.v)) {
            uf.unite(aresta.u, aresta.v);
            mst[aresta.u].push_back({aresta.v, aresta.peso});
            mst[aresta.v].push_back({aresta.u, aresta.peso});
        }
    }
    std::cerr << "INFO: Construção da MST concluída.\n";

    for (int i = 0; i < num_consultas; ++i) {
        // --- DEBUG PRINT ---
        if (i > 0 && i % 100 == 0) {
            std::cerr << "INFO: Processando consulta #" << i << "...\n";
        }
        int origem, destino;
        if (!(std::cin >> origem >> destino)) {
             std::cerr << "ERRO: Falha ao ler a linha da consulta #" << i + 1 << ". Verifique o arquivo de entrada.\n";
            return 1;
        }
        origem--;
        destino--;
        
        int resultado = bfs_gargalo(origem, destino, num_ilhas, mst);
        std::cout << resultado << "\n";
    }
    std::cerr << "INFO: Processamento de todas as consultas concluído.\n";

    return 0;
}