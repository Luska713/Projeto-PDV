#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <fstream>
#include <chrono>
#include <ctime>

using namespace std;

/**
 * @brief Limpa a tela.
 *
 * Esta função limpa a tela do terminal, seja em Windows ou Linux. Também imprime na tela o cabeçalho do programa em estilo ASCII art.
 *
 * @param void Não requer nenhum parâmetro.
 * @return Não retorna valor, mas imprime na tela mensagem pré-programada.
 * @note O cabeçalho pode ser alterado, de acordo com o objetivo.
 */
void limparTela();

/**
 * @brief Exibe o menu principal do sistema.
 *
 * Esta função limpa a tela e apresenta as opções principais do programa para o usuário.
 *
 * @param void Não requer nenhum parâmetro.
 * @return Não retorna valor, mas imprime as opções do menu na tela.
 */
void exibirMenu();

// Estrutura de dados para representar um produto
struct Product {
    int id; // ID do produto
    string name; // Nome do produto
    double price; // Preço do produto
    int quantity; // Quantidade em estoque
};

// Estrutura de dados para representar uma transação de caixa
struct Transaction {
    string timestamp; // Data e hora da transação
    string type;      // Tipo de transação (e.g., "Deposito", "Retirada", "Venda")
    double amount;    // Valor da transação
    double balanceAfterTransaction; // Saldo após a transação
};

// Estrutura para gerenciar o inventário de produtos
struct Inventory {
    vector<Product> products; // Vetor de produtos
};

// Funções de gerenciamento de produtos

/**
 * @brief Carrega os produtos de um arquivo CSV para o inventário.
 *
 * Esta função lê um arquivo CSV contendo informações de produtos (ID, Nome, Preço, Quantidade) e os adiciona ao objeto Inventory.
 * Ignora a primeira linha (cabeçalho) e lida com possíveis erros de formato ou conversão.
 *
 * @param inventory Referência para o objeto Inventory onde os produtos serão carregados.
 * @param filename Nome do arquivo CSV a ser lido.
 * @return bool Retorna true se os produtos foram carregados com sucesso, false caso contrário.
 */
bool loadProductsFromCSV(Inventory& inventory, const string& filename);

/**
 * @brief Salva os produtos do inventário em um arquivo CSV.
 *
 * Esta função escreve os produtos atualmente no inventário em um arquivo CSV, incluindo um cabeçalho.
 * Os preços são formatados com duas casas decimais.
 *
 * @param inventory Referência constante para o objeto Inventory a ser salvo.
 * @param filename Nome do arquivo CSV onde os produtos serão salvos.
 * @return bool Retorna true se os produtos foram salvos com sucesso, false caso contrário.
 */
bool saveProductsToCSV(const Inventory& inventory, const string& filename);

/**
 * @brief Lista todos os produtos cadastrados no inventário.
 *
 * Limpa a tela e exibe uma lista formatada de todos os produtos, mostrando ID, Nome, Preço e Quantidade.
 * Informa se não houver produtos cadastrados. Aguarda a interação do usuário para retornar.
 *
 * @param inventory Referência constante para o objeto Inventory contendo os produtos.
 * @param waitForEnter Se verdadeiro, a função aguardará o usuário pressionar Enter antes de retornar.
 * @return void Não retorna valor, mas imprime a lista de produtos na tela.
 */
void listProducts(const Inventory& inventory, bool waitForEnter = true);

/**
 * @brief Adiciona um novo produto ao inventário.
 *
 * Solicita ao usuário o ID, nome, preço e quantidade inicial do novo produto. Verifica se o ID já existe e se o preço e a quantidade são válidos.
 * Se for válido, adiciona o produto ao inventário e o salva automaticamente no arquivo CSV.
 *
 * @param inventory Referência para o objeto Inventory onde o novo produto será adicionado.
 * @return void Não retorna valor, mas modifica o inventário e exibe mensagens de status.
 */
void addProduct(Inventory& inventory);

/**
 * @brief Exclui um produto do inventário com base no ID.
 *
 * Solicita ao usuário o ID do produto a ser excluído. Se o produto for encontrado, ele é removido do inventário
 * e as mudanças são salvas no arquivo CSV. Exibe mensagens de sucesso ou de produto não encontrado.
 *
 * @param inventory Referência para o objeto Inventory de onde o produto será removido.
 * @return void Não retorna valor, mas modifica o inventário e exibe mensagens de status.
 */
bool deleteProduct(Inventory& inventory);

// Funções de gerenciamento de transações de caixa

/**
 * @brief Carrega as transações de caixa de um arquivo CSV.
 *
 * @param transactions Referência para o vetor de transações onde os dados serão carregados.
 * @param cashBalance Referência para o saldo atual do caixa, que será atualizado com base nas transações.
 * @param filename Nome do arquivo CSV a ser lido.
 * @return bool Retorna true se as transações foram carregadas com sucesso, false caso contrário.
 */
bool loadTransactionsFromCSV(vector<Transaction>& transactions, double& cashBalance, const string& filename);

/**
 * @brief Salva uma única transação de caixa em um arquivo CSV.
 *
 * @param transaction A transação a ser salva.
 * @param filename Nome do arquivo CSV para salvar a transação.
 * @return bool Retorna true se a transação foi salva com sucesso, false caso contrário.
 */
bool saveTransactionToCSV(const Transaction& transaction, const string& filename);

// Função caso 1: Iniciar Nova Venda

/**
 * @brief Inicia o processo de uma nova venda.
 *
 * Permite ao usuário adicionar produtos à venda digitando seus IDs. A venda é finalizada digitando '0'.
 * Gera um recibo da venda em um arquivo de texto com base na data e hora e exibe o resumo final na tela.
 *
 * @param inventory Referência para o objeto Inventory contendo os produtos disponíveis.
 * @param cashBalance Referência para o saldo atual do caixa, que será atualizado com o valor da venda.
 * @param transactions Referência para o vetor de transações onde a transação de venda será adicionada.
 * @return void Não retorna valor, mas gerencia o fluxo da venda, salva o recibo e exibe resumos.
 */
void iniciarVenda(Inventory& inventory, double& cashBalance, vector<Transaction>& transactions);

// Função caso 2: Consultar Produtos

/**
 * @brief Gerencia o submenu de consulta de produtos.
 *
 * Apresenta opções para listar, adicionar ou excluir produtos do inventário.
 * Permite navegar entre essas opções e retornar ao menu principal.
 *
 * @param inventory Referência para o objeto Inventory a ser gerenciado.
 * @return void Não retorna valor, mas controla o fluxo do submenu de consulta de produtos.
 */
void consultarProdutos(Inventory& inventory);

// Função caso 3: Gerenciamento de Caixa

/**
 * @brief Gerencia as operações de caixa, como depósito, retirada e consulta de saldo.
 *
 * Permite ao usuário interagir com o saldo do caixa, adicionando ou removendo fundos.
 *
 * @param cashBalance Uma referência para o saldo atual do caixa, permitindo que a função o modifique.
 * @param transactions Referência para o vetor de transações onde as transações de depósito/retirada serão adicionadas.
 * @return void Não retorna valor, mas atualiza o saldo do caixa e exibe mensagens de status.
 */
void gerenciarCaixa(double& cashBalance, vector<Transaction>& transactions);

// Nova função para gerenciar o estoque

/**
 * @brief Gerencia o estoque de produtos.
 *
 * Permite ao usuário adicionar/remover quantidade de produtos existentes no estoque.
 *
 * @param inventory Referência para o objeto Inventory a ser gerenciado.
 * @return void Não retorna valor.
 */
void gerenciarEstoque(Inventory& inventory);
