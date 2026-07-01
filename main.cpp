#include "functions.h"
#include <iostream>

using namespace std;

int main() {
    int opcao = 0; // Opção do menu inicializada em zero
    bool rodando = true; // Flag para controlar o loop principal
    Inventory inventory; // Inicialza o inventário de produtos vazio
    double cashBalance = 0.0; // Inicializa o saldo do caixa zerado
    vector<Transaction> transactions; // Inicializa o vetor de transações vazio

    // Tenta carregar produtos de um arquivo CSV
    if (!loadProductsFromCSV(inventory, "products.csv")) {
        cerr << "Nenhum arquivo de produtos encontrado ou erro ao carregar. Iniciando com inventario vazio ou padrao." << endl;
        // Se o carregamento falhar, inicializa com alguns produtos de exemplo
        if (inventory.products.empty()) {
            inventory.products.push_back({260601, "Mouse Logitech", 17.50, 10});
            inventory.products.push_back({260602, "Teclado Logitech", 34.25, 15});
            inventory.products.push_back({260603, "Pendrive Sandisk 4GB", 16.00, 20});
            inventory.products.push_back({260604, "Gamepad Ipega M-320", 22.50, 30});
            inventory.products.push_back({260605, "Suporte celular Tech-09", 9.90, 25});
            saveProductsToCSV(inventory, "products.csv"); // Salva os produtos padrão
        }
    }

    // Tenta carregar o histórico de transações de caixa
    loadTransactionsFromCSV(transactions, cashBalance, "cash_history.csv");

    while (rodando) {
        exibirMenu();

        if (!(cin >> opcao)) {
            // Tratamento de erros: Limpa o erro do input se o usuário digitar uma letra
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida! Pressione Enter para continuar..." << endl;
            cin.get();
            continue;
        }

        switch (opcao) {
            case 1:
                iniciarVenda(inventory, cashBalance, transactions);
                break;
            case 2:
                consultarProdutos(inventory);
                break;
            case 3:
                gerenciarCaixa(cashBalance, transactions);
                break;
            case 4:
                gerenciarEstoque(inventory);
                break;
            case 5:
                limparTela();
                cout << "Saindo do sistema. Ate logo!" << endl;
                cout << "Pressione Enter para continuar..." << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
                rodando = false;
                break;
            default:
                cout << "Opcao invalida! Pressione Enter para continuar..." << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
                break;
        }
    }

    return 0;
}
