# Solucionador e Visualizador para o Problema "Caminhão"

Este projeto contém as soluções para o problema "Caminhão", proposto nos exercícios de "Grafos e Redes Sociais" da PUC-Campinas. Ele é dividido em duas partes principais:

1.  **Solução de Alta Performance (C++):** Um programa em C++ que resolve o problema principal de forma extremamente eficiente, ideal para entradas de dados muito grandes.
2.  **Script de Visualização (Python):** Um script em Python que gera uma imagem do grafo, destacando as "pontes de interesse" (a Árvore Geradora Máxima), para cumprir os requisitos de plotagem e justificativa do trabalho.

---

## Parte 1: Solução de Alta Performance (C++)

Este programa encontra a capacidade máxima que um caminhão pode transportar entre duas ilhas, otimizado para lidar com um grande número de consultas.

### Algoritmo Utilizado

A solução é baseada na construção de uma **Árvore Geradora Máxima (Maximum Spanning Tree - MST)**.

1.  **Pré-processamento:** As pontes são ordenadas por capacidade, e uma MST é construída usando o algoritmo de Kruskal com a estrutura de dados Union-Find.
2.  **Consultas:** Para cada consulta, uma **Busca em Largura (BFS)** é executada na MST para encontrar o "gargalo" do caminho de forma rápida e segura (evitando estouro de pilha).

### Requisitos (C++)

* Um compilador C++, como o **g++**. (Veja as seções de instalação no README anterior se necessário).

### Como Usar (C++)

1.  **Compile o Programa:** Abra o terminal na pasta do projeto e execute:
    ```bash
    g++ -std=c++17 -O2 -o caminhao caminhao.cpp
    ```
2.  **Prepare o Arquivo de Entrada:** Crie um arquivo de texto (ex: `entrada.txt`) com os dados do problema.

3.  **Execute o Programa:** Use o terminal para rodar o programa, redirecionando o arquivo de entrada para ele:
    ```bash
    ./caminhao < entrada.txt
    ```
    Para salvar a saída em um arquivo:
    ```bash
    ./caminhao < entrada.txt > saida_cpp.txt
    ```

---

## Parte 2: Script de Visualização (Python)

Este script cumpre os requisitos de gerar um grafo visual e evidenciar as "pontes de interesse", que são as pontes que compõem a Árvore Geradora Máxima (MST).

### Requisitos (Python)

* Python 3.
* Bibliotecas: `matplotlib`, `networkx`.

### Como Usar (Python)

A maneira correta de gerenciar as dependências de um projeto Python é usando um **ambiente virtual**. Siga os passos abaixo.

**1. Crie o Ambiente Virtual**

Na pasta do seu projeto, execute o seguinte comando no terminal. Isso criará uma pasta `venv` com uma instalação isolada do Python.
```bash
python -m venv venv
```

**2. Ative o Ambiente Virtual**

Você precisa ativar o ambiente para poder usá-lo. O comando muda dependendo do seu sistema:

* **No Linux ou macOS (shell Bash/Zsh):**
    ```bash
    source venv/bin/activate
    ```
* **No Linux (shell Fish):**
    ```bash
    source venv/bin/activate.fish
    ```
* **No Windows (CMD):**
    ```powershell
    .\venv\Scripts\activate
    ```
* **No Windows (PowerShell):**
    ```powershell
    venv\Scripts\Activate.ps1
    ```
Após ativar, você verá `(venv)` no início do seu prompt do terminal.

**3. Instale as Bibliotecas**

Com o ambiente ativo, instale o `networkx` e o `matplotlib`:
```bash
pip install matplotlib networkx
```

**4. Execute o Script de Visualização**

Agora, você pode rodar o `visualizador.py`, redirecionando o mesmo arquivo de entrada que você usou para o programa C++.

```bash
python visualizador.py < entrada.txt
```

O script irá gerar um arquivo de imagem chamado `grafo_visualizado.png` na mesma pasta. Neste gráfico, as pontes normais estarão em cinza, e as **pontes de interesse (a MST) estarão destacadas em vermelho**.

**5. Desative o Ambiente**

Quando terminar, você pode sair do ambiente virtual com o comando:
```bash
deactivate
```