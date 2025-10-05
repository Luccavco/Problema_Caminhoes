import sys

# Aumenta o limite de recursão para buscas em grafos grandes
sys.setrecursionlimit(20000)

# --- Estrutura Union-Find para construir a MST ---
class UnionFind:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [1] * n

    def find(self, i):
        if self.parent[i] == i:
            return i
        self.parent[i] = self.find(self.parent[i])
        return self.parent[i]

    def union(self, i, j):
        root_i = self.find(i)
        root_j = self.find(j)
        if root_i != root_j:
            if self.rank[root_i] > self.rank[root_j]:
                self.parent[root_j] = root_i
            else:
                self.parent[root_i] = root_j
                if self.rank[root_i] == self.rank[root_j]:
                    self.rank[root_j] += 1
            return True
        return False

# --- Função de busca na árvore (DFS) para encontrar o gargalo ---
def dfs(u, alvo, pai, min_cap, adj):
    if u == alvo:
        return min_cap
    
    for v, peso in adj[u]:
        if v != pai:
            resultado = dfs(v, alvo, u, min(min_cap, peso), adj)
            if resultado != -1:
                return resultado
    return -1

# --- Programa Principal Otimizado ---
def problema_caminhao_otimizado():
    try:
        # 1. Ler a entrada
        num_ilhas, num_pontes, num_consultas = map(int, sys.stdin.readline().split())

        pontes = []
        for _ in range(num_pontes):
            u, v, peso = map(int, sys.stdin.readline().split())
            pontes.append((peso, u - 1, v - 1)) # (peso, u, v) para facilitar a ordenação

        # 2. Construir a Árvore Geradora Máxima (MST)
        # Ordena as pontes pela capacidade, da maior para a menor
        pontes.sort(key=lambda x: x[0], reverse=True)
        
        uf = UnionFind(num_ilhas)
        mst = {i: [] for i in range(num_ilhas)}
        num_arestas_mst = 0
        
        for peso, u, v in pontes:
            if uf.union(u, v):
                mst[u].append((v, peso))
                mst[v].append((u, peso))
                num_arestas_mst += 1
                if num_arestas_mst == num_ilhas - 1:
                    break

        # 3. Processar as consultas na MST
        for _ in range(num_consultas):
            origem, destino = map(int, sys.stdin.readline().split())
            origem -= 1
            destino -= 1
            
            # Executa uma busca (DFS) na árvore para encontrar o gargalo
            resultado = dfs(origem, destino, -1, float('inf'), mst)
            print(resultado if resultado != -1 else 0)

    except (IOError, ValueError):
        pass

# --- Roda o programa principal ---
problema_caminhao_otimizado()