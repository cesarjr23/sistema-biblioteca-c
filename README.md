
# Sistema de Gerenciamento de Biblioteca em C

Projeto acadêmico desenvolvido como atividade MAPA da disciplina de Linguagem e Técnicas de Programação, do curso de Engenharia de Software.

## Sobre o projeto

O sistema tem como objetivo gerenciar as operações de uma biblioteca, permitindo o cadastro de livros e usuários, o controle de empréstimos e devoluções, além da geração de relatórios.

O projeto foi desenvolvido exclusivamente em linguagem C, utilizando os conceitos de lógica de programação estudados durante a disciplina.

## Funcionalidades

### Gerenciamento de livros

- Cadastro de livros;
- Pesquisa por código, título ou autor;
- Listagem do acervo;
- Busca avançada com múltiplos critérios;
- Controle de exemplares disponíveis.

### Gerenciamento de usuários

- Cadastro de usuários;
- Pesquisa por matrícula ou nome;
- Listagem de usuários cadastrados.

### Gerenciamento de empréstimos

- Realização de empréstimos;
- Devolução de livros;
- Renovação de empréstimos;
- Listagem de empréstimos ativos;
- Cálculo automático do prazo de devolução;
- Controle de disponibilidade dos livros.

### Relatórios

- Livros mais emprestados;
- Usuários com empréstimos em atraso.

### Armazenamento de dados

- Salvamento dos registros em arquivos TXT;
- Carregamento dos dados ao iniciar o programa;
- Geração automática de backups.

## Conceitos aplicados

- Variáveis e constantes;
- Operadores aritméticos, relacionais e lógicos;
- Estruturas condicionais;
- Estruturas de repetição;
- Vetores;
- Strings;
- Structs;
- Funções e passagem de parâmetros;
- Manipulação de arquivos;
- Validação de entradas;
- Modularização de código.

## Tecnologias e ferramentas

- Linguagem C (padrão C99);
- Visual Studio Code;
- Compilador GCC;
- Git e GitHub.

## Estrutura do projeto

```text
sistema-biblioteca-c/
├── mapa_juliocesar.c
├── README.md
└── .gitignore
```

Os arquivos de armazenamento e backup são gerados automaticamente durante a execução do programa.

## Como executar

### Compilação

```bash
gcc mapa_juliocesar.c -o biblioteca.exe -Wall -Wextra -std=c99
```

### Execução no Windows

```powershell
.\biblioteca.exe
```

Após a execução, o sistema apresentará o menu principal, permitindo a navegação entre as funcionalidades disponíveis.

## Testes e validações

O sistema foi submetido a 16 etapas de testes funcionais, contemplando:

- Compilação e execução;
- Cadastros e pesquisas;
- Empréstimos, devoluções e renovações;
- Controle de estoque;
- Identificação de empréstimos em atraso;
- Geração de relatórios;
- Validação de entradas inválidas;
- Persistência dos dados;
- Geração de backups automáticos.

Todas as etapas planejadas foram concluídas com sucesso.

## Objetivo acadêmico

Consolidar os conhecimentos fundamentais da linguagem C por meio do desenvolvimento de uma aplicação prática, aplicando lógica de programação, organização de código, estruturas de dados e armazenamento persistente.

## Manual do usuário

Para consultar as instruções de instalação, execução e utilização
das funcionalidades do sistema, acesse o [Manual do Usuário](MANUAL.md).

## Autor

**Júlio César de Paula Júnior**

Estudante de Engenharia de Software.
