# Solucionador do Problema "Caminhão" (Grafos)

[cite_start]Este projeto contém uma solução de alta performance em C++ para o problema "Caminhão", proposto nos exercícios de "Grafos e Redes Sociais" da PUC-Campinas[cite: 151, 155].

[cite_start]O objetivo do programa é, dado um mapa de ilhas conectadas por pontes com diferentes capacidades de peso, encontrar a capacidade máxima que um caminhão pode transportar entre duas ilhas específicas[cite: 186, 187]. A solução é otimizada para lidar com um grande número de consultas em um mesmo mapa.

## Algoritmo Utilizado

A solução é baseada na construção de uma **Árvore Geradora Máxima (Maximum Spanning Tree - MST)**, que garante a rota de maior capacidade entre quaisquer dois pontos.

1.  **Pré-processamento:**
    * As pontes (arestas) do grafo são lidas e ordenadas por sua capacidade de peso, da maior para a menor.
    * Uma MST é construída usando o **algoritmo de Kruskal**, auxiliado pela estrutura de dados **Union-Find** para detectar ciclos de forma eficiente. Isso cria um "esqueleto" do grafo original contendo apenas as rotas de maior capacidade.
2.  **Consultas:**
    * Para cada par de ilhas (origem e destino), uma **Busca em Largura (BFS)** é executada *apenas na MST*.
    * A busca encontra o caminho único entre os dois pontos na árvore e determina o "gargalo" (a ponte de menor capacidade nesse caminho), que é a resposta final.

Este método é significativamente mais rápido do que executar um algoritmo de busca para cada consulta no grafo completo.

## Requisitos

Para compilar e executar este projeto, você precisará de:
* Um compilador C++ que suporte a versão C++17 ou superior. O mais comum é o **g++**.

#### Verificando o compilador
Você pode verificar se tem o g++ instalado abrindo o terminal e digitando:
```bash
g++ --version
```

#### Instalando o compilador
* **Em Linux (Ubuntu/Debian):**
    ```bash
    sudo apt update
    sudo apt install build-essential
    ```
* **Em macOS:**
    Instale as Ferramentas de Linha de Comando do Xcode:
    ```bash
    xcode-select --install
    ```
* **Em Windows:**
    A maneira mais fácil é instalar o **MinGW-w64** (através do MSYS2) ou usar o **WSL (Subsistema do Windows para Linux)** para ter um ambiente Linux completo.

## Como Usar

Siga os passos abaixo para compilar e executar o programa.

### 1. Salve o Código
Salve o código-fonte C++ em um arquivo chamado `caminhao.cpp`.

### 2. Compile o Programa
Abra o terminal na pasta onde você salvou o arquivo e execute o seguinte comando para compilar o código com otimizações de velocidade:

```bash
g++ -std=c++17 -O2 -o caminhao caminhao.cpp
```
* `g++`: Chama o compilador.
* `-std=c++17`: Especifica a versão do C++.
* `-O2`: Ativa otimizações de performance.
* `-o caminhao`: Define o nome do arquivo executável de saída como `caminhao`.

### 3. Prepare o Arquivo de Entrada
Crie um arquivo de texto (ex: `entrada.txt`) com os dados do problema, seguindo o formato especificado.

### 4. Execute o Programa
Use o terminal para executar o programa compilado, redirecionando o conteúdo do seu arquivo de entrada para ele.

```bash
./caminhao < entrada.txt
```
A saída será impressa diretamente no terminal. Se quiser salvar a saída em um arquivo de texto (ex: `saida.txt`), use:
```bash
./caminhao < entrada.txt > saida.txt
```

## Formato da Entrada

O arquivo de entrada deve seguir a seguinte estrutura:

1.  A primeira linha contém três números inteiros: `I` (número de ilhas), `P` (número de pontes) e `S` (número de consultas).
2.  As próximas `P` linhas contêm a descrição de cada ponte, com três números: `U` (ilha de origem), `V` (ilha de destino) e `W` (capacidade de peso da ponte).
3.  As últimas `S` linhas contêm as consultas, cada uma com dois números: `X` (ilha de origem da consulta) e `Y` (ilha de destino da consulta).

### Exemplo de Uso

1.  Crie um arquivo chamado `exemplo_entrada.txt` com o conteúdo:
    ```
    4 5 4
    1 2 9
    1 3 0
    2 3 8
    2 4 7
    3 4 4
    1 4
    2 1
    3 1
    4 3
    ```
2.  Compile o programa (se ainda não o fez): `g++ -std=c++17 -O2 -o caminhao caminhao.cpp`
3.  Execute com o arquivo de exemplo: `./caminhao < exemplo_entrada.txt`
4.  A saída esperada no terminal será:
    ```
    7
    9
    8
    7
    ```