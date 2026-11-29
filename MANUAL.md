# Manual do Usuário

## 1. Apresentação

O Sistema de Gerenciamento de Biblioteca foi desenvolvido em linguagem C e permite cadastrar livros e usuários, realizar empréstimos, devoluções e renovações, além de consultar relatórios.

O programa funciona através de menus no terminal, nos quais o usuário deve digitar o número correspondente à opção desejada.

## 2. Compilação e execução

Para utilizar o sistema, é necessário possuir um compilador C, como o GCC.

Compile o programa utilizando:

```bash
gcc mapa_juliocesar.c -o biblioteca.exe -Wall -Wextra -std=c99
```

Execute o programa no PowerShell:

```powershell
.\biblioteca.exe
```

## 3. Menu principal

| Opção | Funcionalidade |
| --- | --- |
| 1 | Livros |
| 2 | Usuários |
| 3 | Empréstimos |
| 4 | Relatórios |
| 0 | Salvar e sair |

## 4. Gerenciamento de livros

- **1 - Cadastrar:** informe o código, título, autor, editora, ano de publicação e quantidade de exemplares disponíveis.
- **2 - Pesquisar por código:** informe o código do livro.
- **3 - Pesquisar por título:** informe o título ou parte dele.
- **4 - Pesquisar por autor:** informe o nome do autor ou parte dele.
- **5 - Listar:** apresenta todos os livros cadastrados.
- **6 - Busca avançada:** permite pesquisar por título, autor e ano de publicação.
- **0 - Voltar:** retorna ao menu principal.

Na busca avançada, os campos de título e autor podem ser deixados em branco. Para ignorar o ano, informe 0.

## 5. Gerenciamento de usuários

- **1 - Cadastrar:** informe a matrícula, nome completo, curso e telefone. A data de cadastro será registrada automaticamente.
- **2 - Pesquisar por matrícula:** informe a matrícula do usuário.
- **3 - Pesquisar por nome:** informe o nome ou parte dele.
- **4 - Listar:** apresenta todos os usuários cadastrados.
- **0 - Voltar:** retorna ao menu principal.

Nas pesquisas por texto, respeite as letras maiúsculas e minúsculas utilizadas no cadastro.

## 6. Gerenciamento de empréstimos

- **1 - Realizar:** informe o código do empréstimo, matrícula do usuário, código do livro e data do empréstimo, na ordem ano, mês e dia.
- **2 - Devolver:** informe o código do empréstimo para realizar a devolução.
- **3 - Renovar:** informe o código do empréstimo para acrescentar sete dias ao prazo de devolução.
- **4 - Listar ativos:** apresenta os empréstimos que ainda não foram devolvidos.
- **0 - Voltar:** retorna ao menu principal.

O prazo inicial de devolução é de sete dias. A quantidade de exemplares disponíveis é atualizada automaticamente após cada empréstimo ou devolução.

## 7. Relatórios

- **1 - Livros mais emprestados:** apresenta os livros e suas respectivas quantidades de empréstimos.
- **2 - Usuários com empréstimos em atraso:** apresenta os empréstimos com prazo de devolução vencido.
- **0 - Voltar:** retorna ao menu principal.

## 8. Armazenamento e backup

Os dados são armazenados automaticamente nos seguintes arquivos:

- `livros.txt`
- `usuarios.txt`
- `emprestimos.txt`

O sistema também gera arquivos de backup:

- `livros_backup.txt`
- `usuarios_backup.txt`
- `emprestimos_backup.txt`

Ao iniciar novamente o programa, os dados salvos são carregados automaticamente.

## 9. Validações do sistema

O programa possui validações que impedem:

- Cadastro de livros com códigos duplicados;
- Empréstimos para usuários inexistentes;
- Empréstimos de livros indisponíveis ou inexistentes;
- Empréstimos duplicados do mesmo livro para o mesmo usuário;
- Devoluções repetidas;
- Renovação de empréstimos em atraso;
- Entradas numéricas e opções de menu inválidas.

## 10. Encerramento

Para encerrar o programa, retorne ao menu principal e selecione a opção **0 - Salvar e sair**.

Dessa forma, os dados serão salvos e estarão disponíveis na próxima execução do sistema.

---

[Voltar ao README](README.md)