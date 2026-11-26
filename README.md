<div align="center">

<img src="assets/C-logo.png" width="120" alt="C Logo" />

# Lista Duplamente Encadeada

![C](https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white)
![GCC](https://img.shields.io/badge/gcc-%23A8B9CC.svg?style=for-the-badge&logo=gnu&logoColor=black)
![Windows](https://img.shields.io/badge/Windows-%230078D6.svg?style=for-the-badge&logo=windows&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-%23FCC624.svg?style=for-the-badge&logo=linux&logoColor=black)
![Code::Blocks](https://img.shields.io/badge/Code%3A%3ABlocks-%2341AD48.svg?style=for-the-badge&logo=codeblocks&logoColor=white)
![Git](https://img.shields.io/badge/git-%23F05033.svg?style=for-the-badge&logo=git&logoColor=white)
![GitHub](https://img.shields.io/badge/github-%23121011.svg?style=for-the-badge&logo=github&logoColor=white)

**Cadastro de alunos em terminal, feito em C com uma lista dinâmica duplamente encadeada (nós alocados com `malloc`).**

</div>

---

## Sobre o projeto

Projeto de estudo da disciplina **Estrutura de Dados I**. A ideia é entender, na prática, como uma lista duplamente encadeada funciona por dentro: como cada nó aponta para o anterior (`ant`) e para o próximo (`prox`), como a lista guarda o começo (`head`) e o fim (`tail`) e quais ponteiros precisam mudar ao inserir ou remover.

É a continuação da [lista simplesmente encadeada](https://github.com/Samuelx0R/Lista-simplesmente-encadeada). Com o ponteiro `tail`, inserir e remover no final **não exige mais percorrer a lista**.

O programa guarda alunos (matrícula, nome e 3 notas) e oferece um menu interativo no terminal para inserir, remover e consultar.

## Funcionalidades

<div align="center">

<table align="center">
  <thead>
    <tr><th align="center">Menu</th><th align="left">Operação</th></tr>
  </thead>
  <tbody>
    <tr><td align="center"><code>N</code></td><td>Criar a lista</td></tr>
    <tr><td align="center"><code>E</code></td><td>Verificar se a lista existe</td></tr>
    <tr><td align="center"><code>C</code></td><td>Verificar se a lista está cheia (sem memória)</td></tr>
    <tr><td align="center"><code>V</code></td><td>Verificar se a lista está vazia</td></tr>
    <tr><td align="center"><code>T</code></td><td>Mostrar o tamanho da lista</td></tr>
    <tr><td align="center"><code>D</code></td><td>Destruir a lista (libera todos os nós)</td></tr>
    <tr><td align="center"><code>O</code></td><td>Abrir o menu de operações (abaixo)</td></tr>
    <tr><td align="center"><code>S</code></td><td>Sair</td></tr>
  </tbody>
</table>

</div>

<div align="center">

**Menu de operações**

<table align="center">
  <thead>
    <tr><th align="center">Opção</th><th align="left">O que faz</th></tr>
  </thead>
  <tbody>
    <tr><td align="center"><code>1</code></td><td>Inserir no <b>início</b></td></tr>
    <tr><td align="center"><code>2</code></td><td>Inserir no <b>final</b></td></tr>
    <tr><td align="center"><code>3</code></td><td>Inserir <b>ordenado</b>, mantendo a ordem crescente de matrícula</td></tr>
    <tr><td align="center"><code>4</code></td><td>Remover do início</td></tr>
    <tr><td align="center"><code>5</code></td><td>Remover do final</td></tr>
    <tr><td align="center"><code>6</code></td><td>Remover pela matrícula (do meio, do início ou do final)</td></tr>
    <tr><td align="center"><code>7</code></td><td>Consultar pela <b>matrícula</b></td></tr>
    <tr><td align="center"><code>8</code></td><td>Consultar pela <b>posição</b></td></tr>
    <tr><td align="center"><code>0</code></td><td>Voltar</td></tr>
  </tbody>
</table>

</div>

Regras que o programa aplica:

- **Lista inexistente:** as operações do menu avisam para criar a lista primeiro, em vez de quebrar.
- **Entradas validadas:** letra onde se espera número faz o programa pedir de novo, e o excesso de um nome longo é descartado. Nas notas, use ponto (`7.5`).
- **Remover ou consultar algo que não existe:** a tela mostra "Nada removido", "Aluno nao encontrado." ou "Posicao nao encontrada.", sem exibir dados inventados.
- **Destruir a lista** libera todos os nós e depois a própria lista, e o ponteiro volta a `NULL`.

## Como usar

### Pré-requisitos

- Um compilador C (**GCC** / MinGW no Windows)
- `make` (opcional, só para facilitar)

### Compilar e executar

```bash
git clone https://github.com/Samuelx0R/Lista-duplamente-encadeada.git
cd Lista-duplamente-encadeada

make            # gera o executável "lista"
./lista         # no Windows: lista.exe
```

Sem `make`:

```bash
gcc -Wall -Wextra -std=c99 -o lista src/*.c
```

Com **Code::Blocks**: abra `ListaDuplamenteEncadeada.cbp` e use *Build and run* (F9).

### Exemplo de uso

Passo a passo para cadastrar um aluno e consultá-lo:

1. No menu principal, digite `N` para criar a lista.
2. Digite `O` (operações) e depois `1`, informe o nome, a matrícula e as 3 notas.
3. Para ver o aluno, abra `O` de novo, escolha `8` e informe a posição `1`.

## Estrutura do projeto

```text
Lista-duplamente-encadeada/
├── assets/
│   └── logo.svg
├── src/
│   ├── main.c                  # só chama o menu
│   ├── interface.c / .h        # menu, leitura e exibição (tudo que fala com o usuário)
│   └── ListaDinEncad.c / .h    # a estrutura de dados em si
├── ListaDuplamenteEncadeada.cbp  # projeto do Code::Blocks
├── Makefile
├── LICENSE
└── README.md
```

O projeto é dividido em três camadas, e cada uma só conhece a de baixo:

```text
main.c  →  interface.c  →  ListaDinEncad.c
(entrada)   (usuário)       (dados)
```

### Como a lista funciona

```c
struct elemento {
    struct aluno al;      // os dados do aluno
    no *prox;             // próximo nó (NULL no último)
    no *ant;              // nó anterior (NULL no primeiro)
};

struct lista {
    no *head;             // primeiro nó
    no *tail;             // último nó
};
```

```text
          head                                  tail
           │                                     │
           ▼                                     ▼
NULL ◄─ [Ayssa] ◄──────► [Samuel] ◄──────► [Sara] ─► NULL
```

As duas structs ficam escondidas no `.c`. O resto do programa só enxerga um ponteiro opaco (`typedef struct lista Lista`) e usa as funções públicas.

**Códigos de retorno das operações**

| Código | Significado |
|:---:|---|
| `1` | Sucesso |
| `0` | Falha: sem memória (inserção) ou matrícula/posição não encontrada (remoção/consulta) |
| `-1` | Lista inválida (ponteiro `NULL`) |
| `-2` | Lista vazia (remoção/consulta) |

**Custo de cada operação** (n = quantidade de alunos)

| Operação | Custo | Por quê |
|---|:---:|---|
| Inserir no início | O(1) | só liga o novo nó antes do `head` |
| Inserir no final | O(1) | o `tail` já aponta para o último |
| Remover do início | O(1) | o `head` passa para o 2º nó |
| Remover do final | O(1) | o `tail` volta usando `ant` |
| Inserir ordenado | O(n) | procura o lugar certo |
| Remover pela matrícula | O(n) | busca sequencial |
| Consultar por matrícula ou posição | O(n) | busca sequencial |
| Tamanho | O(n) | conta os nós |

## Pontos fortes

- **Encapsulamento (TAD):** as structs do nó e da lista ficam no `.c`, e a interface só usa as funções públicas.
- **Código organizado em camadas:** a `main` é limpa, a interface é separada e a lista não imprime nada.
- **Inserção e remoção nas duas pontas em O(1)**, com `head` e `tail`.
- **Entradas validadas:** leitura com `fgets` e conversão com `sscanf`.
- **Memória sob controle:** a lista é liberada ao destruir e ao sair. Testado com AddressSanitizer e UBSan, sem erros nos cenários executados.
- **Portável:** o comando de limpar a tela se adapta ao sistema (Windows ou Linux).
- Compila sem avisos com `-Wall -Wextra` (usando o `make` do projeto).

## Melhorias futuras

- [ ] **Matrícula única:** hoje a inserção aceita matrículas repetidas.
- [ ] Aceitar só notas entre 0 e 10 e matrículas positivas.
- [ ] Avisar no menu quando a lista estiver vazia, usando o código `-2`.
- [ ] Juntar o código repetido das inserções e consultas em funções auxiliares.
- [ ] **Implementar a lista circular**, reaproveitando a mesma organização em camadas.
- [ ] Mostrar todos os alunos, do início ao fim e do fim ao início.
- [ ] Salvar e carregar a lista de um arquivo.
- [ ] Criar testes automatizados para as funções da lista.

## O que eu pratiquei

- Encadeamento nos dois sentidos, com os ponteiros `ant` e `prox`
- Manter `head` e `tail` corretos em cada inserção e remoção
- Alocação e liberação de memória com `malloc` e `free`
- Leitura segura do teclado com `fgets` e `sscanf`
- Tipo abstrato de dados e modularização em vários arquivos (`.c` e `.h`)
- Depuração e testes com casos de borda

## Licença

Distribuído sob a licença MIT. Veja o arquivo [LICENSE](LICENSE).

---

<div align="center">

<img src="assets/logo.svg" alt="Lista Duplamente Encadeada: três nós ligados nos dois sentidos, com head e tail" width="640">

</div>
