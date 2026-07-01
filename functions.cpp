#include "functions.h"
#include <iostream>
#include <limits>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <chrono>
#include <ctime>
#include <algorithm>

using namespace std;

// Função para limpar a tela
void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
        // Banner em ASCII Art para a tela inicial
        cout << R"(
    ===================================================================
     ____                  _
    |  _ \ ___  ___  _ __ | | _____      ____ _ _ __ ___
    | |_) / _ \/ _ \| '_ \| |/ _ \ \ /\ / / _` | '__/ _ \
    |  __/  __/ (_) | |_) | |  __/\ V  V / (_| | | |  __/
    |_|   \___|\___/|_|__/|_|\___| \_/\_/\__,__|_|  \___|
                    |_|   Artigos de informática
    ===================================================================
                      SISTEMA DE PONTO DE VENDA
    ===================================================================
    )" << endl;
}

// Função para exibir o menu
void exibirMenu() {
    limparTela();

    cout << "1. Iniciar Nova Venda" << endl;
    cout << "2. Consultar Produtos" << endl;
    cout << "3. Gerenciamento de Caixa" << endl;
    cout << "4. Gerenciamento de Estoque" << endl;
    cout << "5. Sair" << endl;
    cout << "-------------------------------------------------------------------" << endl;
    cout << "Escolha uma opcao (1-5): ";
}

// Funções de gerenciamento de produtos

// Carrega os produtos de um arquivo CSV para o inventário.
bool loadProductsFromCSV(Inventory& inventory, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Erro: Nao foi possivel abrir o arquivo " << filename << endl;
        return false;
    }

    string line;
    // Ignorar a linha do cabeçalho se houver
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string id_str, name, price_str, quantity_str;
        // Separar os campos do CSV
        if (getline(ss, id_str, ',') && getline(ss, name, ',') && getline(ss, price_str, ',') && getline(ss, quantity_str, ',')) {
            try {
                int id = stoi(id_str);
                double price = stod(price_str);
                int quantity = stoi(quantity_str);
                inventory.products.push_back({id, name, price, quantity});
            } catch (const invalid_argument& e) {
                cerr << "Erro ao converter dados no CSV: " << e.what() << " na linha: " << line << endl;
                continue;
            } catch (const out_of_range& e) {
                cerr << "Dados fora do intervalo no CSV: " << e.what() << " na linha: " << line << endl;
                continue;
            }
        } else {
            cerr << "Erro: Formato de linha invalido no CSV: " << line << endl;
        }
    }
    file.close();
    return true;
}

// Salva os produtos do inventário em um arquivo CSV.
bool saveProductsToCSV(const Inventory& inventory, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Erro: Nao foi possivel salvar no arquivo " << filename << endl;
        return false;
    }

    file << "ID,Nome,Preco,Quantidade\n";
    for (const auto& product : inventory.products) {
        file << product.id << ","
             << product.name << ","
             << fixed << setprecision(2) << product.price << ","
             << product.quantity << "\n";
    }
    file.close();
    return true;
}

// Lista todos os produtos cadastrados no inventário.
void listProducts(const Inventory& inventory, bool waitForEnter) {
    limparTela();
    cout << "=== LISTA DE PRODUTOS ===" << endl;
    if (inventory.products.empty()) {
        cout << "Nenhum produto cadastrado." << endl;
    }
    else {
        cout << left << setw(10) << "ID" << setw(30) << "Nome" << setw(10) << "Preço" << setw(12) << "Quantidade" << endl;
        cout << string(62, '-') << endl;
        for (const auto& product : inventory.products) {
            cout << left << setw(10) << product.id
                 << setw(30) << product.name
                 << "R$" << fixed << setprecision(2) << setw(7) << product.price
                 << setw(12) << product.quantity << endl;
        }
    }
    cout << "-------------------------------------------------------------------" << endl;
    if (waitForEnter) {
        cout << "Pressione Enter para voltar ao menu de consulta...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpa o buffer
        cin.get();
    }
}

// Adiciona um novo produto ao inventário.
void addProduct(Inventory& inventory) {
    limparTela();
    cout << "=== ADICIONAR NOVO PRODUTO ===" << endl;
    Product newProduct;

    cout << "Digite o ID do produto: ";
    cin >> newProduct.id;

    // Verifica se o ID já existe
    for (const auto& p : inventory.products) {
        if (p.id == newProduct.id) {
            cout << "Erro: ID de produto ja existente. \nPressione Enter para continuar..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            return;
        }
    }

    cout << "Digite o nome do produto: ";
    cin.ignore(); // Limpa o buffer antes de ler a string
    getline(cin, newProduct.name);

    cout << "Digite o preço do produto: R$";
    cin >> newProduct.price;

    if (newProduct.price <= 0) {
        cout << "Erro: O preço deve ser maior que zero. \nPressione Enter para continuar..." << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        return;
    }

    cout << "Digite a quantidade inicial do produto: ";
    cin >> newProduct.quantity;

    if (newProduct.quantity < 0) {
        cout << "Erro: A quantidade nao pode ser negativa. \nPressione Enter para continuar..." << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        return;
    }

    inventory.products.push_back(newProduct);
    cout << "Produto \"" << newProduct.name << "\" adicionado com sucesso! \nPressione Enter para continuar..." << endl;
    // Salva automaticamente o inventário após adicionar um produto
    saveProductsToCSV(inventory, "products.csv");
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Exclui um produto do inventário com base no ID.
bool deleteProduct(Inventory& inventory) {
    limparTela();
    cout << "=== EXCLUIR PRODUTO ===" << endl;
    int productIdToDelete;

    cout << "Digite o ID do produto a ser excluido (0 para cancelar): ";
    while (!(cin >> productIdToDelete)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. Digite um numero para o ID: ";
    }

    if (productIdToDelete == 0) {
        cout << "Exclusao cancelada. Pressione Enter para continuar...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        return false;
    }

    // Encontra o produto
    auto it = find_if(inventory.products.begin(), inventory.products.end(),
                        [productIdToDelete](const Product& p) {
                            return p.id == productIdToDelete;
                        });

    if (it != inventory.products.end()) {
        string productName = it->name; // Armazena o nome antes de apagar para a mensagem
        inventory.products.erase(it); // Apaga o produto localizado
        saveProductsToCSV(inventory, "products.csv"); // Salva as mudanças
        cout << "Produto \"" << productName << "\" (ID: " << productIdToDelete << ") excluido com sucesso! \nPressione Enter para continuar...";
    } else {
        cout << "Produto com ID " << productIdToDelete << " nao encontrado. \nPressione Enter para continuar...";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    return true;
}

// Carrega as transações de caixa de um arquivo CSV.
bool loadTransactionsFromCSV(vector<Transaction>& transactions, double& cashBalance, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        // Não é um erro se o arquivo não existir na primeira execução
        cashBalance = 0.0;
        transactions.clear();
        return false;
    }

    string line;
    getline(file, line); // Ignorar cabeçalho
    transactions.clear(); // Limpa transações existentes para recarregar
    cashBalance = 0.0; // Resetar saldo antes de recalculá-lo

    while (getline(file, line)) {
        stringstream ss(line);
        string timestamp_str, type_str, amount_str, balance_after_str;
        if (getline(ss, timestamp_str, ',') &&
            getline(ss, type_str, ',') &&
            getline(ss, amount_str, ',') &&
            getline(ss, balance_after_str, ',')) {
            try {
                double amount = stod(amount_str);
                double balanceAfter = stod(balance_after_str);
                transactions.push_back({timestamp_str, type_str, amount, balanceAfter});
                // O último saldo registrado no arquivo é o saldo atual
                cashBalance = balanceAfter;
            } catch (const invalid_argument& e) {
                cerr << "Erro ao converter dados de transacao no CSV: " << e.what() << " na linha: " << line << endl;
                continue;
            }
            catch (const out_of_range& e) {
                cerr << "Dados de transacao fora do intervalo no CSV: " << e.what() << " na linha: " << line << endl;
                continue;
            }
        } else {
            cerr << "Erro: Formato de linha de transacao invalido no CSV: " << line << endl;
        }
    }
    file.close();
    return true;
}

// Salva uma única transação de caixa em um arquivo CSV.
bool saveTransactionToCSV(const Transaction& transaction, const string& filename) {
    ofstream file(filename, ios::app); // Abre em modo append (adicionar conteúdo)
    if (!file.is_open()) {
        cerr << "Erro: Nao foi possivel abrir o arquivo de transacoes para escrita " << filename << endl;
        return false;
    }
    // Se o arquivo estiver vazio, escreve o cabeçalho primeiro
    if (file.tellp() == 0) {
        file << "Timestamp,Tipo,Valor,SaldoApos\n";
    }
    file << transaction.timestamp << ","
         << transaction.type << ","
         << fixed << setprecision(2) << transaction.amount << ","
         << fixed << setprecision(2) << transaction.balanceAfterTransaction << "\n";
    file.close();
    return true;
}

/**
 * @brief Exibe um resumo da venda atual em andamento.
 *
 * Limpa a tela e mostra os itens adicionados à venda, suas quantidades e o preço total acumulado.
 *
 * @param currentSale Um vetor de pares, onde cada par contém um Product e sua quantidade.
 * @param total O valor total da venda atual.
 * @param errorMessage Uma mensagem de erro opcional a ser exibida.
 * @return void Não retorna valor, mas imprime o resumo da venda na tela.
 */
void displaySaleSummary(const vector<pair<Product, int>>& currentSale, double total, const string& errorMessage = "") {
    limparTela();
    cout << "=== NOVA VENDA ===" << endl;
    cout << "(Digite 0 para finalizar a venda, C para cancelar, X para remover produto)" << endl;
    cout << "\n=== RESUMO DA VENDA ===" << endl;
    if (currentSale.empty()) {
        cout << "Nenhum item adicionado ainda." << endl;
    } else {
        for (const auto& item : currentSale) {
            cout << left << setw(8) << item.first.id << " " << setw(25) << item.first.name
                 << " x " << setw(4) << item.second
                 << " = R$" << fixed << setprecision(2) << item.first.price * item.second << endl;
        }
    }
    cout << "-------------------------------------------------------------------" << endl;
    cout << "TOTAL: R$" << fixed << setprecision(2) << total << endl;
    cout << "-------------------------------------------------------------------" << endl;

    if (!errorMessage.empty()) {
        cout << errorMessage << endl; // Mostra mensagem de erro depois do sumário
    }
}
// A função acima é utilizada apenas internamente servindo como helper direto para iniciarVenda, por isso não está declarada em functions.h

// Inicia o processo de uma nova venda.
void iniciarVenda(Inventory& inventory, double& cashBalance, vector<Transaction>& transactions) {
    vector<pair<Product, int>> currentSale;
    double total = 0.0;
    string input;
    bool saleActive = true;
    bool saleCanceled = false;
    string currentErrorMessage = ""; // Variável para conter a mensagem de erro

    // Limpa o buffer de entrada antes de iniciar a venda
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (saleActive) {
        displaySaleSummary(currentSale, total, currentErrorMessage); // Entra mensagem de erro
        currentErrorMessage = ""; // Limpa para a próxima interação

        cout << "(0 = finalizar, C = cancelar, X = remover)\nDigite o ID do produto: ";

        cin >> input;

        if (input == "0") {
            saleActive = false;
            break;
        } else if (input == "C" || input == "c") {
            saleCanceled = true;
            saleActive = false;
            cout << "Venda cancelada.\nPressione Enter para continuar...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            return;
        } else if (input == "X" || input == "x") {
            if (currentSale.empty()) {
                cout << "Nenhum item na venda para remover.\nPressione Enter para continuar...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
                continue;
            }

            int productIdToRemove;
            int quantityToRemove;
            cout << "Digite o ID do produto a remover: ";
            while (!(cin >> productIdToRemove)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida. Digite um numero para o ID: ";
            }

            auto it = find_if(currentSale.begin(), currentSale.end(),
                                [productIdToRemove](const pair<Product, int>& item) {
                                    return item.first.id == productIdToRemove;
                                });

            if (it != currentSale.end()) {
                string productName = it->first.name; // Armazena o nome antes de apagar para a mensagem
                cout << "Quantos itens de '" << productName << "' deseja remover (1-" << it->second << "): ";
                while (!(cin >> quantityToRemove) || quantityToRemove <= 0 || quantityToRemove > it->second) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Quantidade invalida. Digite um numero entre 1 e " << it->second << ": ";
                }
                total -= (it->first.price * quantityToRemove);
                it->second -= quantityToRemove;
                // Restestaura a quantidade para o inventório se o item for removido da venda atual
                for (auto& p : inventory.products) {
                    if (p.id == productIdToRemove) {
                        p.quantity += quantityToRemove;
                        break;
                    }
                }

                if (it->second == 0) {
                    currentSale.erase(it);
                }
                cout << quantityToRemove << " item(s) de '" << productName << "' removido(s).\nPressione Enter para continuar...";
            } else {
                cout << "Produto com ID " << productIdToRemove << " nao encontrado na venda.\nPressione Enter para continuar...";
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            continue;
        }

        int productId = 0;
        try {
            productId = stoi(input);
        } catch (const invalid_argument& e) {
            currentErrorMessage = "Entrada invalida. Digite um numero para o ID, 0, C ou X.";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpa o buffer para a próxima entrada
            continue;
        } catch (const out_of_range& e) {
            currentErrorMessage = "Numero fora do intervalo. Digite um numero para o ID, 0, C ou X.";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpa o buffer para a próxima entrada
            continue;
        }

        // Busca o produto no inventário
        Product *foundProduct = nullptr;
        for (auto& p : inventory.products) {
            if (p.id == productId) {
                foundProduct = &p;
                break;
            }
        }

        if (foundProduct) {
            if (foundProduct->quantity > 0) { // Checa se o produto está no estoque
                // Verifica se o produto já está na venda
                bool productAlreadyInSale = false;
                for (auto& item : currentSale) {
                    if (item.first.id == productId) {
                        item.second++; // Incrementa a quantidade
                        productAlreadyInSale = true;
                        break;
                    }
                }

                if (!productAlreadyInSale) {
                    currentSale.push_back({*foundProduct, 1}); // Adiciona com quantidade 1
                }
                total += foundProduct->price;
                foundProduct->quantity--; // Decrementa quantidade do inventório
            } else {
                currentErrorMessage = "Produto com ID " + to_string(productId) + " indisponivel no estoque.";
            }
        } else {
            currentErrorMessage = "Produto com ID " + to_string(productId) + " nao encontrado.";
        }
    }

    if (saleCanceled) {
        // Se a venda for cancelada, retorna todos os itens para o inventório
        for (const auto& item : currentSale) {
            for (auto& p : inventory.products) {
                if (p.id == item.first.id) {
                    p.quantity += item.second;
                    break;
                }
            }
        }
        saveProductsToCSV(inventory, "products.csv"); // Salva o inventório atualizado
        return;
    }

    // Finaliza e salva a venda
    limparTela();
    cout << "=== VENDA FINALIZADA ===" << endl;
    if (currentSale.empty()) {
        cout << "Nenhum item foi adicionado a esta venda." << endl;
    } else {
        cout << "\n=== RESUMO DA VENDA ===" << endl;
        // Gerar o nome do arquivo com base na data e hora
        auto now = chrono::system_clock::now();
        time_t now_c = chrono::system_clock::to_time_t(now);
        tm *ltm = localtime(&now_c); // Usa localtime para a hora local, gmtime para UTC

        stringstream ss_filename;
        ss_filename << put_time(ltm, "%y%m%d-%H%M%S") << ".txt";
        string filename = ss_filename.str();

        ofstream receiptFile(filename);
        if (receiptFile.is_open()) {
            receiptFile << "=== CUPOM DE VENDA ===\n";
            receiptFile << put_time(ltm, "%d/%m/%Y %H:%M:%S") << "\n";
            receiptFile << "---------------------------------------------------\n";
            receiptFile << left << setw(8) << "ID" << " " << setw(25) << "Produto" << " x " << setw(4) << "Qtde" << " = " << "Subtotal" << "\n";
            receiptFile << "---------------------------------------------------\n";
            for (const auto& item : currentSale) {
                receiptFile << left << setw(8) << item.first.id << " " << setw(25) << item.first.name
                            << " x " << setw(4) << item.second
                            << " = R$" << fixed << setprecision(2) << item.first.price * item.second << "\n";
            }
            receiptFile << "---------------------------------------------------\n";
            receiptFile << "TOTAL: R$" << fixed << setprecision(2) << total << "\n";
            receiptFile.close();
            cout << "Recibo salvo em: " << filename << endl;
        } else {
            cerr << "Erro ao criar arquivo de recibo: " << filename << endl;
        }

        // Exibe na tela ID, Nome, Quantidade e Subtotal para cada item
        for (const auto& item : currentSale) {
            cout << left << setw(8) << item.first.id << " " << setw(25) << item.first.name
                 << " x " << setw(4) << item.second
                 << " = R$" << fixed << setprecision(2) << item.first.price * item.second << endl;
        }
        cout << "-------------------------------------------------------------------" << endl;
        cout << "TOTAL: R$" << fixed << setprecision(2) << total << endl;

        // Adicionar o total da venda ao saldo do caixa
        cashBalance += total;

        // Registrar a transação de venda
        stringstream ss_timestamp;
        ss_timestamp << put_time(ltm, "%Y-%m-%d %H:%M:%S");
        transactions.push_back({ss_timestamp.str(), "Venda", total, cashBalance});
        saveTransactionToCSV(transactions.back(), "cash_history.csv");

        saveProductsToCSV(inventory, "products.csv"); // Salva o inventório atualizado após a venda

    }
    cout << "-------------------------------------------------------------------" << endl;
    cout << "Pressione Enter para voltar ao menu principal...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpa o buffer antes de esperar pelo Enter
    string dummyLine;
    getline(cin, dummyLine); // Aguarda o usuário pressionar Enter
}

// Gerencia o submenu de consulta de produtos.
void consultarProdutos(Inventory& inventory) {
    int subOption = 0;
    bool subMenuRunning = true;

    while (subMenuRunning) {
        limparTela();
        cout << "=== CONSULTA DE PRODUTOS ===" << endl;
        cout << "1. Listar Todos os Produtos" << endl;
        cout << "2. Adicionar Novo Produto" << endl;
        cout << "3. Excluir Produto" << endl;
        cout << "4. Voltar ao Menu Principal" << endl;
        cout << "-------------------------------------------------------------------" << endl;
        cout << "Escolha uma opcao (1-4): ";

        while (!(cin >> subOption)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Digite um numero (1-4): ";
        }

        switch (subOption) {
            case 1:
                listProducts(inventory, true); // Parâmetro verdadeiro para esperar pelo Enter
                break;
            case 2:
                addProduct(inventory);
                break;
            case 3:
                deleteProduct(inventory);
                break;
            case 4:
                subMenuRunning = false;
                break;
            default:
                cout << "Opcao invalida! Pressione Enter para continuar..." << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
                break;
        }
    }
}

// Gerencia as operações de caixa, como depósito, retirada e consulta de saldo.
void gerenciarCaixa(double& cashBalance, vector<Transaction>& transactions) {
    int subOption = 0;
    double amount;
    bool subMenuRunning = true;

    while (subMenuRunning) {
        limparTela();
        cout << "=== GERENCIAMENTO DE CAIXA ===" << endl;
        cout << "Saldo atual: R$" << fixed << setprecision(2) << cashBalance << endl;
        cout << "-------------------------------------------------------------------" << endl;
        cout << "Historico de Transacoes:" << endl;
        if (transactions.empty()) {
            cout << "Nenhuma transacao registrada ainda." << endl;
        }
        else {
            cout << left << setw(20) << "Data/Hora" << setw(15) << "Tipo" << setw(10) << "Valor" << setw(15) << "Saldo Após" << endl;
            cout << string(60, '-') << endl;
            for (const auto& t : transactions) {
                cout << left << setw(20) << t.timestamp
                     << setw(15) << t.type
                     << "R$" << setw(8) << fixed << setprecision(2) << t.amount
                     << "R$" << setw(13) << fixed << setprecision(2) << t.balanceAfterTransaction << endl;
            }
        }
        cout << "-------------------------------------------------------------------" << endl;
        cout << "1. Depositar Fundos" << endl;
        cout << "2. Retirar Fundos" << endl;
        cout << "3. Voltar ao Menu Principal" << endl;
        cout << "-------------------------------------------------------------------" << endl;
        cout << "Escolha uma opcao (1-3): ";

        while (!(cin >> subOption)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Digite um numero (1-3): ";
        }

        auto now = chrono::system_clock::now();
        time_t now_c = chrono::system_clock::to_time_t(now);
        tm *ltm = localtime(&now_c);
        stringstream ss_timestamp;
        ss_timestamp << put_time(ltm, "%Y-%m-%d %H:%M:%S");

        switch (subOption) {
            case 1: // Depositar
                cout << "Digite o valor a depositar: R$";
                while (!(cin >> amount) || amount <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Valor invalido. Digite um valor positivo: R$";
                }
                cashBalance += amount;
                cout << "Deposito de R$" << fixed << setprecision(2) << amount << " realizado. Novo saldo: R$" << cashBalance << endl;
                transactions.push_back({ss_timestamp.str(), "Deposito", amount, cashBalance});
                saveTransactionToCSV(transactions.back(), "cash_history.csv");
                break;
            case 2: // Retirar
                cout << "Digite o valor a retirar: R$";
                while (!(cin >> amount) || amount <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Valor invalido. Digite um valor positivo: R$";
                }
                if (cashBalance >= amount) {
                    cashBalance -= amount;
                    cout << "Retirada de R$" << fixed << setprecision(2) << amount << " realizada. Novo saldo: R$" << cashBalance << endl;
                    transactions.push_back({ss_timestamp.str(), "Retirada", -amount, cashBalance}); // Retirada como valor negativo para o registro
                    saveTransactionToCSV(transactions.back(), "cash_history.csv");
                } else {
                    cout << "Saldo insuficiente! Saldo atual: R$" << fixed << setprecision(2) << cashBalance << endl;
                }
                break;
            case 3: // Voltar
                subMenuRunning = false;
                break;
            default:
                cout << "Opcao invalida! Pressione Enter para continuar..." << endl;
                break;
        }
        if (subMenuRunning) {
            cout << "Pressione Enter para continuar...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }
}

// Gerencia o estoque de produtos.
void gerenciarEstoque(Inventory& inventory) {
    int subOption = 0;
    bool subMenuRunning = true;

    while (subMenuRunning) {
        limparTela();
        cout << "=== GERENCIAMENTO DE ESTOQUE ===" << endl;
        listProducts(inventory, false); // Parâmetro falso para não esperar pelo Enter
        cout << "-------------------------------------------------------------------" << endl;
        cout << "1. Adicionar Quantidade a um Produto Existente" << endl;
        cout << "2. Remover Quantidade de um Produto Existente" << endl;
        cout << "3. Voltar ao Menu Principal" << endl;
        cout << "-------------------------------------------------------------------" << endl;
        cout << "Escolha uma opcao (1-3): ";

        while (!(cin >> subOption)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Digite um numero (1-3): ";
        }

        int productId;
        int quantityChange;
        Product* targetProduct = nullptr;

        if (subOption == 1 || subOption == 2) {
            cout << "Digite o ID do produto: ";
            while (!(cin >> productId)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida. Digite um numero para o ID: ";
            }
            // Encontrar o produto
            for (auto& p : inventory.products) {
                if (p.id == productId) {
                    targetProduct = &p;
                    break;
                }
            }
            if (!targetProduct) {
                cout << "Produto com ID " << productId << " nao encontrado.\nPressione Enter para continuar...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
                continue;
            }
        }

        switch (subOption) {
            case 1: // Adicionar Quantidade
                cout << "Digite a quantidade a adicionar: ";
                while (!(cin >> quantityChange) || quantityChange <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Quantidade invalida. Digite um valor positivo: ";
                }
                targetProduct->quantity += quantityChange;
                cout << quantityChange << " unidades adicionadas ao produto \"" << targetProduct->name << "\". Novo estoque: " << targetProduct->quantity << ".";
                saveProductsToCSV(inventory, "products.csv");
                break;
            case 2: // Remover Quantidade
                cout << "Digite a quantidade a remover: ";
                while (!(cin >> quantityChange) || quantityChange <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Quantidade invalida. Digite um valor positivo: ";
                }
                if (targetProduct->quantity >= quantityChange) {
                    targetProduct->quantity -= quantityChange;
                    cout << quantityChange << " unidades removidas do produto \"" << targetProduct->name << "\". Novo estoque: " << targetProduct->quantity << ".";
                    saveProductsToCSV(inventory, "products.csv");
                } else {
                    cout << "Estoque insuficiente! Disponivel: " << targetProduct->quantity << ".";
                }
                break;
            case 3: // Voltar
                subMenuRunning = false;
                break;
            default:
                cout << "\nOpcao invalida! Pressione Enter para continuar..." << endl;
                break;
        }
        if (subMenuRunning) {
            cout << "\nPressione Enter para continuar...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }
}
