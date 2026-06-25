#include <iostream>
#include <queue>
#include <vector>
#include <string>

using namespace std;

// =========================
// CAMIAO
// =========================
class Camiao
{
public:
    int id;
    string matricula;
    string tipoCarga;
    string paisOrigem;

    Camiao(int _id, string mat, string tipo, string pais)
        : id(_id), matricula(mat), tipoCarga(tipo), paisOrigem(pais) {}

    void mostrar()
    {
        cout << "ID: " << id
             << " | " << matricula
             << " | " << tipoCarga
             << " | " << paisOrigem << endl;
    }
};

// =========================
// TERMINAL
// =========================
class Terminal
{
public:
    int id;
    string tipoCarga;
    bool ocupado;
    Camiao *atual;

    Terminal(int _id, string tipo)
    {
        id = _id;
        tipoCarga = tipo;
        ocupado = false;
        atual = nullptr;
    }

    bool podeReceber(Camiao c)
    {
        return (!ocupado && c.tipoCarga == tipoCarga);
    }

    void receber(Camiao *c)
    {
        atual = c;
        ocupado = true;
    }

    void liberar()
    {
        atual = nullptr;
        ocupado = false;
    }

    void mostrar()
    {
        cout << "Terminal " << id << " (" << tipoCarga << ") -> ";
        if (ocupado)
            cout << "OCUPADO com " << atual->matricula;
        else
            cout << "LIVRE";
        cout << endl;
    }
};

// =========================
// SIMULADOR
// =========================
class Simulador
{
private:
    queue<Camiao> fila;
    vector<Camiao> atendidos;
    vector<Terminal> terminais;

    int idAtual = 1;

public:
    Simulador()
    {
        terminais.push_back(Terminal(1, "Combustivel"));
        terminais.push_back(Terminal(2, "Contentor"));
        terminais.push_back(Terminal(3, "Alimentos"));
    }

    // =========================
    // 1. REGISTRAR CAMIAO
    // =========================
    void registrar()
    {
    
        string mat, pais, v1, v2, v3;
        bool valido;
        int op;

        do {
        cout << "Digite as primeiras 3 letras da Matricula: ";
        cin >> v1;
        valido = (v1.length() == 3);

        for(char c : v1){
            if(!isalpha(c)){
                valido = false;
                break;
            }
        }
        if(!valido)
            cout << "Entrada invalida. Digite apenas 3 letras.\n";

    } while(!valido);

    do {
        cout << "Digite 3 numeros da Matricula: ";
        cin >> v2;
        valido = (v2.length() == 3);
        for(char c : v2){
            if(!isdigit(c)){
                valido = false;
                break;
            }
        }
        if(!valido)
            cout << "Entrada invalida. Digite apenas 3 numeros.\n";

    } while(!valido);

    do {
        cout << "Digite as ultimas 2 letras da Matricula: ";
        cin >> v3;
        valido = (v3.length() == 2);
        for(char c : v3){
            if(!isalpha(c)){
                valido = false;
                break;
            }
        }
        if(!valido)
            cout << "Entrada invalida. Digite apenas 2 letras.\n";

    } while(!valido);

    for(char &c : v1) c = toupper(c);
    for(char &c : v3) c = toupper(c);
    string resultado = v1 + "-" + v2 + "-" + v3;

        cout << "Pais origem: ";
        cin >> pais;

        cout << "Tipo carga:\n";
        cout << "1-Combustivel\n2-Contentor\n3-Alimentos\nEscolha: ";
        cin >> op;

        string tipo;
        if (op == 1)
            tipo = "Combustivel";
        else if (op == 2)
            tipo = "Contentor";
        else
            tipo = "Alimentos";

        Camiao c(idAtual++, mat, tipo, pais);
        fila.push(c);

        cout << "Camiao adicionado a fila!\n";
    }

    // =========================
    // 2. VER FILA
    // =========================
    void verFila()
    {
        if (fila.empty())
        {
            cout << "Fila vazia.\n";
            return;
        }

        queue<Camiao> temp = fila;

        cout << "===== FILA =====\n";
        while (!temp.empty())
        {
            temp.front().mostrar();
            temp.pop();
        }
    }

    // =========================
    // 3. PROCESSAR CAMIAO
    // =========================
    void processar()
    {
        if (fila.empty())
        {
            cout << "Fila vazia.\n";
            return;
        }

        Camiao c = fila.front();
        fila.pop();

        for (auto &t : terminais)
        {
            if (t.podeReceber(c))
            {
                t.receber(new Camiao(c));
                cout << "Camiao " << c.matricula
                     << " entrou no Terminal " << t.id << endl;
                return;
            }
        }

        cout << "Terminal ocupado. Volta depois...\n";
        fila.push(c);
    }

    // =========================
    // 4. VER TERMINAIS
    // =========================
    void verTerminais()
    {
        cout << "===== TERMINAIS =====\n";
        for (auto &t : terminais)
        {
            t.mostrar();
        }
    }

    // =========================
    // 5. ESTATISTICAS
    // =========================
    void estatisticas()
    {
        cout << "===== ESTATISTICAS =====\n";
        cout << "Em fila: " << fila.size() << endl;
        cout << "Atendidos: " << atendidos.size() << endl;
    }

    // =========================
    // 6. LIBERAR TERMINAL
    // =========================
    void liberarTerminal()
    {
        int op;

        cout << "Escolha terminal:\n";
        for (auto &t : terminais)
        {
            cout << t.id << " - " << t.tipoCarga << endl;
        }

        cin >> op;

        for (auto &t : terminais)
        {
            if (t.id == op)
            {
                if (t.ocupado)
                {
                    atendidos.push_back(*t.atual);
                    t.liberar();
                    cout << "Terminal liberado!\n";
                }
                else
                {
                    cout << "Terminal ja esta livre.\n";
                }
                return;
            }
        }

        cout << "Terminal invalido.\n";
    }

    // =========================
    // MENU
    // =========================
    void menu()
    {
        int op;

        do
        {
            cout << "\n=============================\n";
            cout << " PORTO DA BEIRA SIMULATOR\n";
            cout << "=============================\n";

            cout << "1. Registrar camiao\n";
            cout << "2. Ver fila\n";
            cout << "3. Processar camiao\n";
            cout << "4. Ver terminais\n";
            cout << "5. Estatisticas\n";
            cout << "6. Liberar terminal\n";
            cout << "0. Sair\n";
            cout << "Escolha: ";

            cin >> op;

            switch (op)
            {
            case 1:
                registrar();
                break;
            case 2:
                verFila();
                break;
            case 3:
                processar();
                break;
            case 4:
                verTerminais();
                break;
            case 5:
                estatisticas();
                break;
            case 6:
                liberarTerminal();
                break;
            case 0:
                cout << "Saindo...\n";
                break;
            default:
                cout << "Opcao invalida\n";
            }

        } while (op != 0);
    }
};

// =========================
// MAIN
// =========================
int main()
{
    Simulador s;
    s.menu();
    return 0;
}
