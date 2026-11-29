/* Sistema de Gerenciamento de Biblioteca | Atividade MAPA - Linguagem e Tecnicas de Programacao.    */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define MAX_LIVROS_USUARIOS 1000
#define MAX_EMPRESTIMOS 5000

typedef struct 
{
  int dia;
  int mes;
  int ano;
} Data;

typedef struct 
{
  int codigo;
  char titulo[101];
  char autor[81];
  char editora[61];
  int ano;
  int disponiveis;
  int status;
} Livro;

typedef struct 
{
  int matricula;
  char nome[101];
  char curso[51];
  char telefone[16];
  Data cadastro;
} Usuario;

typedef struct 
{
  int codigo;
  int matricula;
  int livro;
  Data inicio;
  Data prevista;
  int status;
} Emprestimo;

Livro livros[MAX_LIVROS_USUARIOS];
Usuario usuarios[MAX_LIVROS_USUARIOS];
Emprestimo emprestimos[MAX_EMPRESTIMOS];
int totalLivros, totalUsuarios, totalEmprestimos;

void lerLinha(const char mensagem[], char textoEntrada[], int quantidade)
{
  int caractere;
  int i;
  int valido = 0;
  while (valido == 0)
  {
    printf("%s", mensagem);
    i = 0;
    valido = 1;
    caractere = getchar();
    while (caractere != '\n' && caractere != EOF)
    {
      if (i < quantidade - 1 && caractere != '|')
      {
        textoEntrada[i] = caractere;
        i++;
      }
      else
      {
        valido = 0;
      }
      caractere = getchar();
    }
    if (caractere == EOF && i == 0)
    {
      exit(0);
    }
    textoEntrada[i] = '\0';
    if (valido == 0)
    {
      printf("Texto muito longo ou caractere | invalido.\n");
    }
  }
}


void lerTexto(const char *mensagem, char *textoEntrada, int quantidade)
{
  do
  {
    lerLinha(mensagem, textoEntrada, quantidade);
    if (textoEntrada[0] == '\0')
    {
      printf("Campo obrigatorio.\n");
    }
  }
  while (textoEntrada[0] == '\0');
}


int lerInteiro(const char *mensagem, int min, int max)
{
  char textoEntrada[80];
  char extra;
  int valor;
  int resultado;
  do
  {
    lerLinha(mensagem, textoEntrada, 80);
    resultado = sscanf(textoEntrada, "%9d %c", &valor, &extra);
    if (resultado == 1 && valor >= min && valor <= max)
    {
      return valor;
    }
    printf("Numero invalido.\n");
  }
  while (1);
}

int diasMes(int mes, int ano)
{
  switch (mes)
  {
    case 2:
      if (ano % 400 == 0)
      {
        return 29;
      }
      else if (ano % 4 == 0 && ano % 100 != 0)
      {
        return 29;
      }
      else
      {
        return 28;
      }
    case 4:
    case 6:
    case 9:
    case 11:
      return 30;
    default:
      return 31;
  }
}

Data somarDias(Data data, int quantidade)
{
  int i;
  for (i = 0; i < quantidade; i++)
  {
    data.dia++;
    if (data.dia > diasMes(data.mes, data.ano))
    {
      data.dia = 1;
      data.mes++;
      if (data.mes > 12)
      {
        data.mes = 1;
        data.ano++;
      }
    }
  }
  return data;
}


long chaveData(Data data)
{
  return ((data.ano * 10000L) + (data.mes * 100)) + data.dia;
}


Data dataAtual(void)
{
  time_t temporario = time(NULL);
  struct tm *informacoes = localtime(&temporario);
  Data data = {1, 1, 1970};
  if (informacoes)
  {
    data.dia = informacoes->tm_mday;
    data.mes = informacoes->tm_mon + 1;
    data.ano = informacoes->tm_year + 1900;
  }
  return data;
}


Data lerData(void)
{
  Data data;
  data.ano = lerInteiro("Ano: ", 1900, 9998);
  data.mes = lerInteiro("Mes: ", 1, 12);
  data.dia = lerInteiro("Dia: ", 1, diasMes(data.mes, data.ano));
  return data;
}


void mostrarData(Data data)
{
  printf("%02d/%02d/%04d", data.dia, data.mes, data.ano);
}


void inicializarBiblioteca(void)
{
  totalLivros = 0;
  totalUsuarios = 0;
  totalEmprestimos = 0;
}


int indiceLivro(int codigo)
{
  int i;
  for (i = 0; i < totalLivros; i++)
  {
    if (livros[i].codigo == codigo)
    {
      return i;
    }
  }

  return -1;
}

int indiceUsuario(int codigo)
{
  int i;
  for (i = 0; i < totalUsuarios; i++)
  {
    if (usuarios[i].matricula == codigo)
    {
      return i;
    }
  }

  return -1;
}


int indiceEmprestimo(int codigo)
{
  int i;
  for (i = 0; i < totalEmprestimos; i++)
  {
    if (emprestimos[i].codigo == codigo)
    {
      return i;
    }
  }

  return -1;
}

int gravarArquivo(const char *nome, int tipo)
{
  FILE *arquivo = fopen(nome, "w");
  int i;
  int sucesso = 1;
  if (arquivo == NULL)
  {
    return 0;
  }
  if (tipo == 0)
  {
    for (i = 0; i < totalLivros; i++)
    {
      Livro livro = livros[i];
      if (fprintf(arquivo, "%d|%s|%s|%s|%d|%d|%d\n", livro.codigo, livro.titulo, livro.autor, livro.editora, livro.ano, livro.disponiveis, livro.status) < 0)
      {
        sucesso = 0;
      }
    }

  }
  if (tipo == 1)
  {
    for (i = 0; i < totalUsuarios; i++)
    {
      Usuario usuario = usuarios[i];
      if (fprintf(arquivo, "%d|%s|%s|%s|%d|%d|%d\n", usuario.matricula, usuario.nome, usuario.curso, usuario.telefone, usuario.cadastro.dia, usuario.cadastro.mes, usuario.cadastro.ano) < 0)
      {
        sucesso = 0;
      }
    }

  }
  if (tipo == 2)
  {
    for (i = 0; i < totalEmprestimos; i++)
    {
      Emprestimo emprestimo = emprestimos[i];
      if (fprintf(arquivo, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%d\n", emprestimo.codigo, emprestimo.matricula, emprestimo.livro, emprestimo.inicio.dia, emprestimo.inicio.mes, emprestimo.inicio.ano, emprestimo.prevista.dia, emprestimo.prevista.mes, emprestimo.prevista.ano, emprestimo.status) < 0)
      {
        sucesso = 0;
      }
    }

  }
  if (fclose(arquivo) != 0)
  {
    sucesso = 0;
  }
  return sucesso;
}


int salvarDados(void)
{
  int sucesso = 1;
  if (gravarArquivo("livros.txt", 0) == 0)
  {
    sucesso = 0;
  }
  if (gravarArquivo("usuarios.txt", 1) == 0)
  {
    sucesso = 0;
  }
  if (gravarArquivo("emprestimos.txt", 2) == 0)
  {
    sucesso = 0;
  }
  if (sucesso == 1)
  {
    if (gravarArquivo("livros_backup.txt", 0) == 0)
    {
      sucesso = 0;
    }
    if (gravarArquivo("usuarios_backup.txt", 1) == 0)
    {
      sucesso = 0;
    }
    if (gravarArquivo("emprestimos_backup.txt", 2) == 0)
    {
      sucesso = 0;
    }
  }
  if (sucesso == 0)
  {
    printf("ATENCAO: falha ao salvar dados ou backup.\n");
  }
  return sucesso;
}

int carregarDados(void)
{
  FILE *arquivo;
  char textoEntrada[512];
  int sucesso = 1;
  arquivo = fopen("livros.txt", "r");
  if (arquivo)
  {
    while (fgets(textoEntrada, sizeof(textoEntrada), arquivo))
    {
      Livro livro;
      if ((totalLivros >= MAX_LIVROS_USUARIOS) || (sscanf(textoEntrada, "%d|%100[^|]|%80[^|]|%60[^|]|%d|%d|%d", &livro.codigo, livro.titulo, livro.autor, livro.editora, &livro.ano, &livro.disponiveis, &livro.status) != 7))
      {
        sucesso = 0;
        break;
      }
      livros[totalLivros] = livro;
      totalLivros++;
    }

    if (ferror(arquivo))
    {
      sucesso = 0;
    }
    fclose(arquivo);
  }
  else
    if (errno != ENOENT)
  {
    sucesso = 0;
  }
  arquivo = fopen("usuarios.txt", "r");
  if (arquivo)
  {
    while (fgets(textoEntrada, sizeof(textoEntrada), arquivo))
    {
      Usuario usuario;
      if ((totalUsuarios >= MAX_LIVROS_USUARIOS) || (sscanf(textoEntrada, "%d|%100[^|]|%50[^|]|%15[^|]|%d|%d|%d", &usuario.matricula, usuario.nome, usuario.curso, usuario.telefone, &usuario.cadastro.dia, &usuario.cadastro.mes, &usuario.cadastro.ano) != 7))
      {
        sucesso = 0;
        break;
      }
      usuarios[totalUsuarios] = usuario;
      totalUsuarios++;
    }

    if (ferror(arquivo))
    {
      sucesso = 0;
    }
    fclose(arquivo);
  }
  else
    if (errno != ENOENT)
  {
    sucesso = 0;
  }
  arquivo = fopen("emprestimos.txt", "r");
  if (arquivo)
  {
    while (fgets(textoEntrada, sizeof(textoEntrada), arquivo))
    {
      Emprestimo emprestimo;
      if ((((totalEmprestimos >= MAX_EMPRESTIMOS) || (sscanf(textoEntrada, "%d|%d|%d|%d|%d|%d|%d|%d|%d|%d", &emprestimo.codigo, &emprestimo.matricula, &emprestimo.livro, &emprestimo.inicio.dia, &emprestimo.inicio.mes, &emprestimo.inicio.ano, &emprestimo.prevista.dia, &emprestimo.prevista.mes, &emprestimo.prevista.ano, &emprestimo.status) != 10)) || (indiceLivro(emprestimo.livro) < 0)) || (indiceUsuario(emprestimo.matricula) < 0))
      {
        sucesso = 0;
        break;
      }
      emprestimos[totalEmprestimos] = emprestimo;
      totalEmprestimos++;
    }

    if (ferror(arquivo))
    {
      sucesso = 0;
    }
    fclose(arquivo);
  }
  else
    if (errno != ENOENT)
  {
    sucesso = 0;
  }
  return sucesso;
}

void cadastrarLivro(void)
{
  Livro livro;
  if (totalLivros == MAX_LIVROS_USUARIOS)
  {
    printf("Limite atingido.\n");
    return;
  }
  livro.codigo = lerInteiro("Codigo: ", 1, 999999999);
  if (indiceLivro(livro.codigo) >= 0)
  {
    printf("Codigo ja cadastrado.\n");
    return;
  }
  lerTexto("Titulo: ", livro.titulo, sizeof(livro.titulo));
  lerTexto("Autor: ", livro.autor, sizeof(livro.autor));
  lerTexto("Editora: ", livro.editora, sizeof(livro.editora));
  livro.ano = lerInteiro("Ano de publicacao: ", 1, dataAtual().ano);
  livro.disponiveis = lerInteiro("Exemplares disponiveis: ", 1, 1000000);
  livro.status = 1;
  livros[totalLivros] = livro;
  totalLivros++;
  if (salvarDados())
  {
    printf("Livro cadastrado.\n");
  }
}

void cadastrarUsuario(void)
{
  Usuario usuario;
  if (totalUsuarios == MAX_LIVROS_USUARIOS)
  {
    printf("Limite atingido.\n");
    return;
  }
  usuario.matricula = lerInteiro("Matricula: ", 1, 999999999);
  if (indiceUsuario(usuario.matricula) >= 0)
  {
    printf("Matricula ja cadastrada.\n");
    return;
  }
  lerTexto("Nome: ", usuario.nome, sizeof(usuario.nome));
  lerTexto("Curso: ", usuario.curso, sizeof(usuario.curso));
  lerTexto("Telefone: ", usuario.telefone, sizeof(usuario.telefone));
  usuario.cadastro = dataAtual();
  usuarios[totalUsuarios] = usuario;
  totalUsuarios++;
  if (salvarDados())
  {
    printf("Usuario cadastrado.\n");
  }
}

void exibirLivro(Livro livro)
{
  printf("%d | %s | %s | %s | %d | Exemplares: %d | ", livro.codigo, livro.titulo, livro.autor, livro.editora, livro.ano, livro.disponiveis);
  if (livro.status == 1)
  {
    printf("Disponivel\n");
  }
  else
  {
    printf("Emprestado\n");
  }
}

void exibirUsuario(Usuario usuario)
{
  printf("%d | %s | %s | %s | Cadastro: ", usuario.matricula, usuario.nome, usuario.curso, usuario.telefone);
  mostrarData(usuario.cadastro);
  printf("\n");
}

int contemTexto(char textoEntrada[], char termo[])
{
  if (strstr(textoEntrada, termo) != NULL)
  {
    return 1;
  }
  return 0;
}

void pesquisarLivros(int modo)
{
  int i;
  int codigo = 0;
  int quantidade = 0;
  int ano = 0;
  char termo[101] = "";
  char auxiliar[81] = "";
  if (modo == 1)
  {
    codigo = lerInteiro("Codigo: ", 1, 999999999);
  }
  if ((modo == 2) || (modo == 3))
  {
    lerTexto("Termo: ", termo, sizeof(termo));
  }
  if (modo == 4)
  {
    lerLinha("Titulo (vazio = qualquer): ", termo, sizeof(termo));
    lerLinha("Autor (vazio = qualquer): ", auxiliar, sizeof(auxiliar));
    ano = lerInteiro("Ano (0 = qualquer): ", 0, 9999);
  }
  for (i = 0; i < totalLivros; i++)
  {
    Livro livro = livros[i];
    int encontrado = 0;
    switch (modo)
    {
      case 0:
        encontrado = 1;
        break;
      case 1:
        if (livro.codigo == codigo)
        {
          encontrado = 1;
        }
        break;
      case 2:
        if (contemTexto(livro.titulo, termo) == 1)
        {
          encontrado = 1;
        }
        break;
      case 3:
        if (contemTexto(livro.autor, termo) == 1)
        {
          encontrado = 1;
        }
        break;
      case 4:
        if (contemTexto(livro.titulo, termo) == 1 && contemTexto(livro.autor, auxiliar) == 1)
        {
          if (ano == 0 || ano == livro.ano)
          {
            encontrado = 1;
          }
        }
        break;
    }
    if (encontrado == 1)
    {
      exibirLivro(livro);
      quantidade++;
    }
  }

  if (quantidade == 0)
  {
    printf("Nenhum livro encontrado.\n");
  }
}

void pesquisarUsuarios(int modo)
{
  int i;
  int codigo = 0;
  int quantidade = 0;
  char termo[101] = "";
  if (modo == 1)
  {
    codigo = lerInteiro("Matricula: ", 1, 999999999);
  }
  if (modo == 2)
  {
    lerTexto("Nome: ", termo, sizeof(termo));
  }
  for (i = 0; i < totalUsuarios; i++)
  {
    if (((modo == 0) || ((modo == 1) && (usuarios[i].matricula == codigo))) || ((modo == 2) && contemTexto(usuarios[i].nome, termo)))
    {
      exibirUsuario(usuarios[i]);
      quantidade++;
    }
  }

  if (quantidade == 0)
  {
    printf("Nenhum usuario encontrado.\n");
  }
}

void realizarEmprestimo(void)
{
  Emprestimo emprestimo;
  int livro;
  int i;
  if (totalEmprestimos == MAX_EMPRESTIMOS)
  {
    printf("Limite atingido.\n");
    return;
  }
  emprestimo.codigo = lerInteiro("Codigo do emprestimo: ", 1, 999999999);
  if (indiceEmprestimo(emprestimo.codigo) >= 0)
  {
    printf("Codigo ja utilizado.\n");
    return;
  }
  emprestimo.matricula = lerInteiro("Matricula: ", 1, 999999999);
  if (indiceUsuario(emprestimo.matricula) < 0)
  {
    printf("Usuario inexistente.\n");
    return;
  }
  emprestimo.livro = lerInteiro("Codigo do livro: ", 1, 999999999);
  livro = indiceLivro(emprestimo.livro);
  if ((livro < 0) || (livros[livro].disponiveis == 0))
  {
    printf("Livro inexistente ou indisponivel.\n");
    return;
  }
  for (i = 0; i < totalEmprestimos; i++)
  {
    if ((emprestimos[i].status && (emprestimos[i].matricula == emprestimo.matricula)) && (emprestimos[i].livro == emprestimo.livro))
    {
      printf("Usuario ja possui este livro.\n");
      return;
    }
  }

  printf("Data do emprestimo:\n");
  emprestimo.inicio = lerData();
  if (chaveData(emprestimo.inicio) > chaveData(dataAtual()))
  {
    printf("Data futura invalida.\n");
    return;
  }
  emprestimo.prevista = somarDias(emprestimo.inicio, 7);
  emprestimo.status = 1;
  emprestimos[totalEmprestimos] = emprestimo;
  totalEmprestimos++;
  livros[livro].disponiveis--;
  if (livros[livro].disponiveis > 0)
  {
    livros[livro].status = 1;
  }
  else
  {
    livros[livro].status = 0;
  }
  salvarDados();
  printf("Devolucao prevista: ");
  mostrarData(emprestimo.prevista);
  printf("\n");
}

void realizarDevolucao(void)
{
  int i = indiceEmprestimo(lerInteiro("Codigo do emprestimo: ", 1, 999999999));
  int livro;
  if ((i < 0) || (emprestimos[i].status == 0))
  {
    printf("Emprestimo inexistente ou devolvido.\n");
    return;
  }
  livro = indiceLivro(emprestimos[i].livro);
  if (livro < 0)
  {
    return;
  }
  emprestimos[i].status = 0;
  livros[livro].disponiveis++;
  livros[livro].status = 1;
  if (salvarDados())
  {
    printf("Devolucao realizada.\n");
  }
}

void renovarEmprestimo(void)
{
  int i = indiceEmprestimo(lerInteiro("Codigo do emprestimo: ", 1, 999999999));
  if ((i < 0) || (emprestimos[i].status == 0))
  {
    printf("Emprestimo inexistente ou devolvido.\n");
    return;
  }
  if (chaveData(emprestimos[i].prevista) < chaveData(dataAtual()))
  {
    printf("Emprestimo em atraso nao pode ser renovado.\n");
    return;
  }
  emprestimos[i].prevista = somarDias(emprestimos[i].prevista, 7);
  salvarDados();
  printf("Novo prazo: ");
  mostrarData(emprestimos[i].prevista);
  printf("\n");
}


void listarEmprestimosAtivos(int atrasados)
{
  int i;
  int quantidade = 0;
  for (i = 0; i < totalEmprestimos; i++)
  {
    Emprestimo emprestimo = emprestimos[i];
    if (emprestimo.status && ((atrasados == 0) || (chaveData(emprestimo.prevista) < chaveData(dataAtual()))))
    {
      int usuario = indiceUsuario(emprestimo.matricula);
      int livro = indiceLivro(emprestimo.livro);
      printf("Emprestimo %d | Usuario: %s (%d) | Livro: %s (%d) | Inicio: ", emprestimo.codigo, usuarios[usuario].nome, emprestimo.matricula, livros[livro].titulo, emprestimo.livro);
      mostrarData(emprestimo.inicio);
      printf(" | Prazo: ");
      mostrarData(emprestimo.prevista);
      if (chaveData(emprestimo.prevista) < chaveData(dataAtual()))
      {
        printf(" | ATRASADO");
      }
      printf("\n");
      quantidade++;
    }
  }

  if (quantidade == 0)
  {
    printf("Nenhum registro encontrado.\n");
  }
}

void relatorioMaisEmprestados(void)
{
  int contagem[MAX_LIVROS_USUARIOS] = {0};
  int ordem[MAX_LIVROS_USUARIOS];
  int i;
  int j;
  int temporario;
  for (i = 0; i < totalLivros; i++)
  {
    ordem[i] = i;
  }

  for (i = 0; i < totalEmprestimos; i++)
  {
    j = indiceLivro(emprestimos[i].livro);
    if (j >= 0)
    {
      contagem[j]++;
    }
  }

  for (i = 0; i < totalLivros; i++)
  {
    for (j = i + 1; j < totalLivros; j++)
    {
      if (contagem[ordem[j]] > contagem[ordem[i]])
      {
        temporario = ordem[i];
        ordem[i] = ordem[j];
        ordem[j] = temporario;
      }
    }

  }

  for (i = 0; (i < totalLivros) && (contagem[ordem[i]] > 0); i++)
  {
    printf("%d | %s | %d emprestimo(s)\n", livros[ordem[i]].codigo, livros[ordem[i]].titulo, contagem[ordem[i]]);
  }

  if (totalLivros == 0 || contagem[ordem[0]] == 0)
  {
    printf("Nenhum emprestimo registrado.\n");
  }
}

void menuLivros(void)
{
  int opcao;
  do
  {
    printf("\n");
    printf("LIVROS\n");
    printf("1 Cadastrar\n");
    printf("2 Pesquisar por codigo\n");
    printf("3 Pesquisar por titulo\n");
    printf("4 Pesquisar por autor\n");
    printf("5 Listar\n");
    printf("6 Busca avancada\n");
    printf("0 Voltar\n");
    opcao = lerInteiro("Opcao: ", 0, 6);
    switch (opcao)
    {
      case 1:
        cadastrarLivro();
        break;
      case 2:
        pesquisarLivros(1);
        break;
      case 3:
        pesquisarLivros(2);
        break;
      case 4:
        pesquisarLivros(3);
        break;
      case 5:
        pesquisarLivros(0);
        break;
      case 6:
        pesquisarLivros(4);
        break;
    }
  }
  while (opcao != 0);
}

void menuUsuarios(void)
{
  int opcao;
  do
  {
    printf("\n");
    printf("USUARIOS\n");
    printf("1 Cadastrar\n");
    printf("2 Pesquisar por matricula\n");
    printf("3 Pesquisar por nome\n");
    printf("4 Listar\n");
    printf("0 Voltar\n");
    opcao = lerInteiro("Opcao: ", 0, 4);
    switch (opcao)
    {
      case 1:
        cadastrarUsuario();
        break;
      case 2:
        pesquisarUsuarios(1);
        break;
      case 3:
        pesquisarUsuarios(2);
        break;
      case 4:
        pesquisarUsuarios(0);
        break;
    }
  }
  while (opcao != 0);
}


void menuEmprestimos(void)
{
  int opcao;
  do
  {
    printf("\n");
    printf("EMPRESTIMOS\n");
    printf("1 Realizar\n");
    printf("2 Devolver\n");
    printf("3 Renovar\n");
    printf("4 Listar ativos\n");
    printf("0 Voltar\n");
    opcao = lerInteiro("Opcao: ", 0, 4);
    switch (opcao)
    {
      case 1:
        realizarEmprestimo();
        break;

      case 2:
        realizarDevolucao();
        break;

      case 3:
        renovarEmprestimo();
        break;

      case 4:
        listarEmprestimosAtivos(0);
        break;

    }

  }
  while (opcao != 0);
}

void menuRelatorios(void)
{
  int opcao;
  do
  {
    printf("\n");
    printf("RELATORIOS\n");
    printf("1 Livros mais emprestados\n");
    printf("2 Usuarios com emprestimos em atraso\n");
    printf("0 Voltar\n");
    opcao = lerInteiro("Opcao: ", 0, 2);
    switch (opcao)
    {
      case 1:
        relatorioMaisEmprestados();
        break;
      case 2:
        listarEmprestimosAtivos(1);
        break;
    }
  }
  while (opcao != 0);
}

int main(void)
{
  int opcao;
  inicializarBiblioteca();
  if (carregarDados() == 0)
  {
    printf("Erro ao carregar arquivos. Verifique os dados antes de continuar.\n");
    return 1;
  }
  do
  {
    printf("\n");
    printf("=== SISTEMA DE GERENCIAMENTO DE BIBLIOTECA ===\n");
    printf("1 Livros\n");
    printf("2 Usuarios\n");
    printf("3 Emprestimos\n");
    printf("4 Relatorios\n");
    printf("0 Salvar e sair\n");
    opcao = lerInteiro("Opcao: ", 0, 4);
    switch (opcao)
    {
      case 1:
        menuLivros();
        break;

      case 2:
        menuUsuarios();
        break;

      case 3:
        menuEmprestimos();
        break;

      case 4:
        menuRelatorios();
        break;

    }

  }
  while (opcao != 0);
  if (salvarDados() == 0)
  {
    return 1;
  }
  return 0;
}

