# Solucionador e Visualizador para o Problema "Caminhão"

Este projeto resolve o "Problema do Caminhão" proposto na disciplina de Grafos e Redes Sociais. Ele é composto por duas partes: um script em Python para visualização do grafo e uma solução de alta performance em C++ para o cálculo das respostas.

---

## Configuração e Instruções de Uso

Siga os passos abaixo em ordem para configurar seu ambiente e executar os programas.

### Passo 1: Instalar Dependências para a Visualização (Python)

Estes são os pré-requisitos para gerar a imagem do grafo.

1.  **Instale o Python 3 e o módulo `venv`:**
    * A maioria dos sistemas Linux/macOS já vem com Python 3. Em sistemas baseados em Ubuntu/Debian, pode ser necessário instalar o `venv`:
        ```bash
        sudo apt update
        sudo apt install python3-venv
        ```

2.  **Crie e Ative o Ambiente Virtual:**
    * Navegue até a pasta do projeto no terminal e crie o ambiente:
        ```bash
        python3 -m venv venv
        ```
    * Ative o ambiente para começar a usá-lo (o comando varia com o sistema):
        * **Linux (Bash/Zsh/Fish) ou macOS:**
            ```bash
            source venv/bin/activate
            ```
        * **Windows (PowerShell):**
            ```powershell
            .\venv\Scripts\Activate.ps1
            ```

3.  **Instale as Bibliotecas de Plotagem:**
    * Com o ambiente virtual ativo (você verá `(venv)` no seu terminal), instale o `matplotlib` e o `networkx`:
        ```bash
        pip install matplotlib networkx
        ```

### Passo 2: Instalar Dependências para a Solução (C++)

Este é o pré-requisito para o programa que faz o cálculo rápido.

1.  **Instale um compilador C++ (`g++`):**
    * **Em Linux (Ubuntu/Debian):**
        ```bash
        sudo apt install build-essential
        ```
    * **Em macOS:**
        ```bash
        xcode-select --install
        ```
    * **Em Windows:** A forma mais recomendada é instalar o **WSL (Subsistema do Windows para Linux)** e, dentro dele, rodar o comando para Linux acima.

### Passo 3: Todos os Comandos de Execução

Após a instalação das dependências, estes são os comandos que você usará no seu dia a dia, sempre com o terminal aberto na pasta do projeto.

1.  **Compilar o Código C++** (só precisa fazer uma vez, ou quando houverem alterações no arquivo `.cpp`):
    ```bash
    g++ -std=c++17 -O2 -o caminhao caminhao.cpp
    ```

2.  **Executar o Cálculo Rápido (C++):**
    * Este comando lê um arquivo de entrada e imprime os resultados numéricos no terminal.
    ```bash
    ./caminhao < nome_do_arquivo_de_entrada.txt
    ```

3.  **Gerar o Gráfico Visual (Python):**
    * Primeiro, certifique-se de que seu ambiente virtual está ativo (`source venv/bin/activate`).
    * Depois, execute o script de visualização. Ele criará um arquivo de imagem `grafo_visualizado.png`.
    ```bash
    python visualizador.py < nome_do_arquivo_de_entrada.txt
    ```

---

## Exemplo Prático (Conforme Solicitado)

Para testar o projeto com o caso de teste simples do professor.

**1. Crie o arquivo `exemplo_entrada.txt`** com o seguinte conteúdo:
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

**2. Execute os comandos** na ordem:
```bash
# Compile o programa C++
g++ -std=c++17 -O2 -o caminhao caminhao.cpp

# Execute o cálculo e veja os resultados no terminal
./caminhao < exemplo_entrada.txt

# Ative o ambiente virtual (se ainda não estiver ativo)
source venv/bin/activate

# Execute a visualização para gerar a imagem
python visualizador.py < exemplo_entrada.txt
```

**Resultado Esperado:**

* O terminal irá imprimir os resultados do cálculo:
    ```
    7
    9
    8
    7
    ```
* Com o comando do visualizador.py, uma imagem chamada `grafo_visualizado.png` será criada na pasta, mostrando o grafo com 4 ilhas e destacando a MST em vermelho.