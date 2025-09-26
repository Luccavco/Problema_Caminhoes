import heapq

# --- Etapa 1: Grafo ---
num_ilhas = 6
origem = 5
destino = 1
grafo = {i: [] for i in range(num_ilhas)}
pontes = [(0, 1, 4), (0, 2, 8), (1, 2, 8), (1, 4, 4), (2, 3, 1), (2, 4, 7), (4, 5, 2), (0, 5, 9), (0, 3, 2)]
for u, v, peso in pontes:
    grafo[u].append((v, peso))
    grafo[v].append((u, peso))

# --- Etapa 2: Variáveis do Algoritmo ---
capacidades = {i: 0 for i in range(num_ilhas)}
capacidades[origem] = float('inf')
predecessor = {} # Novo dicionário para rastrear o caminho

# --- Etapa 3: Fila de Prioridade ---
fila_prioridade = [(-capacidades[origem], origem)]

# --- Etapa 4: Laço Principal ---
while fila_prioridade:
    capacidade_atual, ilha_atual = heapq.heappop(fila_prioridade)
    capacidade_atual = -capacidade_atual

    if capacidade_atual < capacidades[ilha_atual]:
        continue

    for ilha_vizinha, peso_ponte in grafo[ilha_atual]:
        nova_capacidade = min(capacidade_atual, peso_ponte)
        if nova_capacidade > capacidades[ilha_vizinha]:
            capacidades[ilha_vizinha] = nova_capacidade
            predecessor[ilha_vizinha] = ilha_atual # Rastreia o caminho
            heapq.heappush(fila_prioridade, (-nova_capacidade, ilha_vizinha))

# --- Etapa 5: Reconstruir e Mostrar o Caminho ---
resultado = capacidades[destino]
print(f"O peso máximo que o caminhão pode transportar de {origem} para {destino} é: {resultado}")

# Lógica para montar o caminho de volta
if resultado > 0:
    caminho = []
    ilha_temp = destino
    while ilha_temp in predecessor:
        caminho.append(ilha_temp)
        ilha_temp = predecessor[ilha_temp]
    caminho.append(origem)
    caminho.reverse() # Inverte para mostrar da origem ao destino
    print("Caminho encontrado:", " -> ".join(map(str, caminho)))
else:
    print("Não foi encontrado um caminho.")