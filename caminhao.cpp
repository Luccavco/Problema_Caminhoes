#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <queue>
#include <chrono>

// As estruturas Aresta e UnionFind e a função bfs_gargalo continuam as mesmas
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

    auto start_time = std::chrono::high_resolution_clock::now();

    int num_ilhas, num_pontes, num_consultas;
    std::cin >> num_ilhas >> num_pontes >> num_consultas;

    std::vector<Aresta> arestas(num_pontes);
    for (int i = 0; i < num_pontes; ++i) {
        std::cin >> arestas[i].u >> arestas[i].v >> arestas[i].peso;
        arestas[i].u--; // Ajusta para contagem a partir de 0
        arestas[i].v--;
    }

    std::sort(arestas.begin(), arestas.end(), [](const Aresta& a, const Aresta& b) {
        return a.peso > b.peso;
    });
    
    UnionFind uf(num_ilhas);
    std::vector<std::vector<std::pair<int, int>>> mst(num_ilhas);
    for (const auto& aresta : arestas) {
        if (uf.find(aresta.u) != uf.find(aresta.v)) {
            uf.unite(aresta.u, aresta.v);
            mst[aresta.u].push_back({aresta.v, aresta.peso});
            mst[aresta.v].push_back({aresta.u, aresta.peso});
        }
    }

    // Processa as S consultas e imprime os resultados principais (saída padrão)
    for (int i = 0; i < num_consultas; ++i) {
        int origem, destino;
        std::cin >> origem >> destino;
        origem--; // Ajusta para contagem a partir de 0
        destino--;
        
        int resultado = bfs_gargalo(origem, destino, num_ilhas, mst);
        std::cout << resultado << "\n";
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end_time - start_time;
    
    // --- RELATÓRIO FINAL DE EXECUÇÃO (IMPRESSO NO FINAL) ---
    // Usamos std::cerr para que essa saída seja separada da saída principal de resultados
    std::cerr << "^ Os Numeros a cima são os resultados das consultas ^";
    std::cerr << "\n=========================================================\n";
    std::cerr << "   RELATÓRIO FINAL DE EXECUÇÃO\n";
    std::cerr << "   Trabalho 2: Problema do Caminhão\n";
    std::cerr << "=========================================================\n";
    std::cerr << "Status: Processamento concluído com sucesso.\n\n";
    std::cerr << "Parâmetros de Entrada Processados:\n";
    std::cerr << "  - Ilhas (I): " << num_ilhas << "\n";
    std::cerr << "  - Pontes (P): " << num_pontes << "\n";
    std::cerr << "  - Entregas (S): " << num_consultas << "\n\n";
    std::cerr << "Metodologia:\n";
    std::cerr << "  - O grafo foi construído e uma Árvore Geradora Máxima (MST)\n";
    std::cerr << "    foi gerada para otimizar a resolução das consultas.\n\n";
    std::cerr << "Resultado:\n";
    std::cerr << "  - Todas as " << num_consultas << " entregas (consultas S) foram respondidas.\n";
    std::cerr << "  - A saída principal contém o peso máximo para cada rota.\n\n";
    std::cerr << "Desempenho:\n";
    std::cerr << "  - Tempo total de execução: " << elapsed.count() << " segundos.\n";
    std::cerr << "=========================================================\n";

    return 0;
}