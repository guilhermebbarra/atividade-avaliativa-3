#include <iostream>
#include <cstdlib>
using namespace std;

class Ordem {
private:
    int tam;

public:
    int *Lista;

    Ordem() {
        tam = 0;
        Lista = NULL;
    }

    ~Ordem() {
        if (Lista != NULL)
            delete[] Lista;
    }

    void Entrada(int n) {
        tam = n;

        if (Lista != NULL)
            delete[] Lista;

        Lista = new int[tam];

        cout << "Digite os " << tam << " elementos:\n";
        for (int i = 0; i < tam; i++)
            cin >> Lista[i];
    }

    void Saida(int n) {
        cout << "Vetor: ";
        for (int i = 0; i < n; i++)
            cout << Lista[i] << " ";
        cout << endl;
    }

    void Bubble(int n) {
        for (int i = 0; i < n - 1; i++)
            for (int j = 0; j < n - i - 1; j++)
                if (Lista[j] > Lista[j + 1]) {
                    int aux = Lista[j];
                    Lista[j] = Lista[j + 1];
                    Lista[j + 1] = aux;
                }
    }

    void Insertion(int n) {
        for (int i = 1; i < n; i++) {
            int chave = Lista[i];
            int j = i - 1;

            while (j >= 0 && Lista[j] > chave) {
                Lista[j + 1] = Lista[j];
                j--;
            }
            Lista[j + 1] = chave;
        }
    }

    void Selection(int n) {
        for (int i = 0; i < n - 1; i++) {
            int min = i;
            for (int j = i + 1; j < n; j++)
                if (Lista[j] < Lista[min])
                    min = j;

            int aux = Lista[i];
            Lista[i] = Lista[min];
            Lista[min] = aux;
        }
    }


    void Intercala(int p, int q, int r) {
        int n1 = q - p + 1;
        int n2 = r - q;

        int *A = new int[n1];
        int *B = new int[n2];

        for (int i = 0; i < n1; i++) A[i] = Lista[p + i];
        for (int j = 0; j < n2; j++) B[j] = Lista[q + 1 + j];

        int i = 0, j = 0, k = p;

        while (i < n1 && j < n2) {
            if (A[i] <= B[j]) Lista[k++] = A[i++];
            else Lista[k++] = B[j++];
        }

        while (i < n1) Lista[k++] = A[i++];
        while (j < n2) Lista[k++] = B[j++];

        delete[] A;
        delete[] B;
    }

    void Merge(int p, int r) {
        if (p < r) {
            int q = (p + r) / 2;
            Merge(p, q);
            Merge(q + 1, r);
            Intercala(p, q, r);
        }
    }


    int Separa(int p, int r) {
        int pivo = Lista[r];
        int i = p - 1;

        for (int j = p; j < r; j++) {
            if (Lista[j] <= pivo) {
                i++;
                int aux = Lista[i];
                Lista[i] = Lista[j];
                Lista[j] = aux;
            }
        }

        int aux = Lista[i + 1];
        Lista[i + 1] = Lista[r];
        Lista[r] = aux;

        return i + 1;
    }

    void Quick(int p, int r) {
        if (p < r) {
            int q = Separa(p, r);
            Quick(p, q - 1);
            Quick(q + 1, r);
        }
    }


    int MenuOrdenar(void) {
        int Opc;
        system("cls");


        cout << "-ESCOLHA UMA OPCAO NO MENU LISTA-\n";
      
        cout << "\n[1] INSERIR DADO NA LISTA\n";
        cout << "[2] ORDENACAO BUBBLESORT\n";
        cout << "[3] ORDENACAO INSERTIONSORT\n";
        cout << "[4] ORDENACAO SELECTIONSORT\n";
        cout << "[5] ORDENACAO MERGESORT\n";
        cout << "[6] ORDENACAO QUICKSORT\n";
        cout << "[7] SAIR DO PROGRAMA\n\n";

        cout << "OPCAO ESCOLHIDA: ";
        cin >> Opc;

        return Opc;
    }
};


int main() {
    Ordem obj;
    int n = 0;
    int op;

    do {
        op = obj.MenuOrdenar();

        switch (op) {
        case 1:
            cout << "Tamanho do vetor: ";
            cin >> n;
            obj.Entrada(n);
            break;

        case 2:
            obj.Bubble(n);
            obj.Saida(n);
            system("pause");
            break;

        case 3:
            obj.Insertion(n);
            obj.Saida(n);
            system("pause");
            break;

        case 4:
            obj.Selection(n);
            obj.Saida(n);
            system("pause");
            break;

        case 5:
            obj.Merge(0, n - 1);
            obj.Saida(n);
            system("pause");
            break;

        case 6:
            obj.Quick(0, n - 1);
            obj.Saida(n);
            system("pause");
            break;
        }

    } while (op != 7);

    return 0;
}
