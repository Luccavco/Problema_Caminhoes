import sys
import networkx as nx
import matplotlib.pyplot as plt

# A classe UnionFind que já usamos, necessária para construir a MST
class UnionFind:
    def __init__(self, n):
        self.parent = list(range(n))
    def find(self, i):
        if self.parent[i] == i:
            return i
        self.parent[i] = self.find(self.parent[i])
        return self.parent[i]
    def union(self, i, j):
        root_i = self.find(i)
        root_j = self.find(j)
        if root_i != root_j:
            self.parent[root_j] = root_i
            return True
        return False

def plotar_grafo():
    """
    Função principal que lê, processa e plota o grafo.
    """
    try:
        # --- 1. Carregar o arquivo ---
        linhas = sys.stdin.readlines()
        if not linhas:
            print("Erro: Entrada vazia.")
            return

        num_ilhas, num_pontes, _ = map(int, linhas[0].split())

        todas_as_pontes = []
        for i in range(1, num_pontes + 1):
            u, v, peso = map(int, linhas[i].split())
            # Armazena com peso primeiro para facilitar ordenação
            todas_as_pontes.append((peso, u - 1, v - 1))

        # --- 2. Evidenciar pontes de interesse (Construir a MST) ---
        todas_as_pontes.sort(key=lambda x: x[0], reverse=True)
        
        uf = UnionFind(num_ilhas)
        pontes_da_mst = []
        
        for peso, u, v in todas_as_pontes:
            if uf.union(u, v):
                pontes_da_mst.append((u, v, peso))

        # --- 3. Gerar o grafo inicial e plotar ---
        G = nx.Graph()
        # Adiciona todas as ilhas (nós)
        G.add_nodes_from(range(num_ilhas))

        # Adiciona todas as pontes (arestas)
        arestas_para_plotar = [(u, v, {'weight': peso}) for peso, u, v in todas_as_pontes]
        G.add_edges_from(arestas_para_plotar)

        print("Gerando o gráfico... Isso pode levar um momento para grafos grandes.")

        # Prepara a visualização
        plt.figure(figsize=(20, 20))
        pos = nx.spring_layout(G, seed=42) # Define a posição dos nós

        # Pega as arestas que NÃO estão na MST
        set_mst = {tuple(sorted((u, v))) for u, v, _ in pontes_da_mst}
        pontes_normais = [edge for edge in G.edges() if tuple(sorted(edge)) not in set_mst]

        # Desenha as pontes normais em cinza e mais finas
        nx.draw_networkx_edges(G, pos, edgelist=pontes_normais, edge_color='gray', alpha=0.7)

        # Desenha as PONTES DE INTERESSE (MST) em vermelho e mais grossas
        nx.draw_networkx_edges(G, pos, edgelist=[(u, v) for u, v, _ in pontes_da_mst], edge_color='red', width=2.0)

        # Desenha os nós e os rótulos
        nx.draw_networkx_nodes(G, pos, node_color='skyblue', node_size=200)
        nx.draw_networkx_labels(G, pos, font_size=8, font_family='sans-serif')
        
        plt.title("Visualização do Grafo com Pontes de Interesse (MST em Vermelho)", size=20)
        plt.axis('off')
        
        # Salva o gráfico em um arquivo de imagem
        plt.savefig("grafo_visualizado.png")
        print("Gráfico salvo como 'grafo_visualizado.png'")
        # Se quiser que a janela do gráfico apareça na tela, descomente a linha abaixo
        # plt.show()

    except (IOError, ValueError, IndexError) as e:
        print(f"Ocorreu um erro ao processar o arquivo: {e}")

# --- Executa a função ---
if __name__ == "__main__":
    plotar_grafo()