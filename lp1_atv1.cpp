#include <iostream>
#include <string>
#include <vector>

using namespace std;


struct Astronauta {
    string cpf;
    string nome;
    int idade;
    bool vivo;
    bool disponivel;

    // Todo astronauta cadastrado começa vivo e disponível.
    Astronauta(string c, string n, int i)
        : cpf(c), nome(n), idade(i), vivo(true), disponivel(true) {}
};

struct Voo {
    int codigo;
    vector<string> passageiros; // Lista CPF
    int estado; // 0: planejado, 1: em curso, 2: sucesso, 3: explosão

    
    Voo(int c) : codigo(c), estado(0) {}
};

vector<Astronauta> todosAstronautas;
vector<Voo> todosVoos;


int buscarAstronauta(string cpf) {
    for (int i = 0; i < (int)todosAstronautas.size(); i++) {
        if (todosAstronautas[i].cpf == cpf) return i;
    }
    return -1;
}

int buscarVoo(int codigo) {
    for (int i = 0; i < (int)todosVoos.size(); i++) {
        if (todosVoos[i].codigo == codigo) return i;
    }
    return -1;
}

// --- Módulos ---

void cmdCadastrarAstronauta() {
    string cpf, nome;
    int idade;
    cin >> cpf >> idade;
    getline(cin >> ws, nome);

    if (buscarAstronauta(cpf) == -1) {
        todosAstronautas.push_back(Astronauta(cpf, nome, idade));
    } else {
        cout << "Erro: Ja existe um astronauta com o CPF " << cpf << endl;
    }
}

void cmdCadastrarVoo() {
    int codigo;
    cin >> codigo;
    if (buscarVoo(codigo) == -1) {
        todosVoos.push_back(Voo(codigo));
    } else {
        cout << "Erro: Ja existe um voo com o codigo " << codigo << endl;
    }
}

void cmdAdicionarAstronauta() {
    string cpf;
    int codigo;
    cin >> cpf >> codigo;

    int idxA = buscarAstronauta(cpf);
    int idxV = buscarVoo(codigo);

    if (idxA == -1 || idxV == -1) {
        cout << "Erro: Astronauta ou voo nao cadastrado." << endl;
        return;
    }

    Voo &v = todosVoos[idxV];
    Astronauta &a = todosAstronautas[idxA];

    if (v.estado != 0) {
        cout << "Erro: O voo nao esta mais em fase de planejamento." << endl;
        return;
    }
    if (!a.vivo) {
        cout << "Erro: O astronauta nao esta vivo." << endl;
        return;
    }
    for (string p : v.passageiros) {
        if (p == cpf) {
            cout << "Erro: Astronauta ja esta neste voo." << endl;
            return;
        }
    }
    v.passageiros.push_back(cpf);
}

void cmdRemoverAstronauta() {
    string cpf;
    int codigo;
    cin >> cpf >> codigo;
    int idxV = buscarVoo(codigo);

    if (idxV != -1 && todosVoos[idxV].estado == 0) {
        Voo &v = todosVoos[idxV];
        for (int i = 0; i < (int)v.passageiros.size(); i++) {
            if (v.passageiros[i] == cpf) {
                v.passageiros.erase(v.passageiros.begin() + i);
                return;
            }
        }
        cout << "Erro: Astronauta nao esta no voo." << endl;
    } else {
        cout << "Erro: Voo inexistente ou nao planejado." << endl;
    }
}

void cmdLancarVoo() {
    int codigo;
    cin >> codigo;
    int idxV = buscarVoo(codigo);

    if (idxV == -1) {
        cout << "Erro: Voo nao encontrado." << endl;
        return;
    }

    Voo &v = todosVoos[idxV];
    if (v.estado != 0 || v.passageiros.empty()) {
        cout << "Erro: Voo deve estar planejado e ter passageiros." << endl;
        return;
    }

    for (string cpf : v.passageiros) {
        int idxA = buscarAstronauta(cpf);
        if (!todosAstronautas[idxA].vivo || !todosAstronautas[idxA].disponivel) {
            cout << "Erro: Astronauta " << todosAstronautas[idxA].nome << " morto ou indisponivel." << endl;
            return;
        }
    }

    v.estado = 1;
    for (string cpf : v.passageiros) {
        todosAstronautas[buscarAstronauta(cpf)].disponivel = false;
    }
}

void cmdExplodirVoo() {
    int codigo;
    cin >> codigo;
    int idxV = buscarVoo(codigo);

    if (idxV != -1 && todosVoos[idxV].estado == 1) {
        todosVoos[idxV].estado = 3;
        for (string cpf : todosVoos[idxV].passageiros) {
            int idxA = buscarAstronauta(cpf);
            todosAstronautas[idxA].vivo = false;
            todosAstronautas[idxA].disponivel = false;
        }
    } else {
        cout << "Erro: Apenas voos em curso podem explodir." << endl;
    }
}

void cmdFinalizarVoo() {
    int codigo;
    cin >> codigo;
    int idxV = buscarVoo(codigo);

    if (idxV != -1 && todosVoos[idxV].estado == 1) {
        todosVoos[idxV].estado = 2;
        for (string cpf : todosVoos[idxV].passageiros) {
            todosAstronautas[buscarAstronauta(cpf)].disponivel = true;
        }
    } else {
        cout << "Erro: Apenas voos em curso podem ser finalizados." << endl;
    }
}

void cmdListarVoos() {
    string labels[] = {"planejados", "em curso", "finalizados com sucesso", "finalizados com explosao"};
    for (int i = 0; i < 4; i++) {
        cout << "Voos " << labels[i] << ":" << endl;
        for (const auto& v : todosVoos) {
            if (v.estado == i) {
                cout << "Codigo: " << v.codigo << " | Estado: " << labels[i] << " | Passageiros: ";
                for (string cpf : v.passageiros) {
                    cout << todosAstronautas[buscarAstronauta(cpf)].nome << " (" << cpf << ") ";
                }
                cout << endl;
            }
        }
    }
}

void cmdListarMortos() {
    for (const auto& a : todosAstronautas) {
        if (!a.vivo) {
            cout << "CPF: " << a.cpf << " | Nome: " << a.nome << " | Voos: ";
            for (const auto& v : todosVoos) {
                if (v.estado > 0) {
                    for (string p : v.passageiros) if (p == a.cpf) cout << v.codigo << " ";
                }
            }
            cout << endl;
        }
    }
}

// --- MAIN ---

int main() {
    string comando;
    while (cin >> comando && comando != "FIM") {
        if (comando == "CADASTRAR_ASTRONAUTA") cmdCadastrarAstronauta();
        else if (comando == "CADASTRAR_VOO") cmdCadastrarVoo();
        else if (comando == "ADICIONAR_ASTRONAUTA") cmdAdicionarAstronauta();
        else if (comando == "REMOVER_ASTRONAUTA") cmdRemoverAstronauta();
        else if (comando == "LANCAR_VOO") cmdLancarVoo();
        else if (comando == "EXPLODIR_VOO") cmdExplodirVoo();
        else if (comando == "FINALIZAR_VOO") cmdFinalizarVoo();
        else if (comando == "LISTAR_VOOS") cmdListarVoos();
        else if (comando == "LISTAR_MORTOS") cmdListarMortos();
        else cout << "Erro: Comando desconhecido." << endl;
    }
    return 0;
}