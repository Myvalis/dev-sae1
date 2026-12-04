#include <iostream>
#include <vector>
#include <limits>
using namespace std;

const int LIGNES = 6;
const int COLONNES = 7;

class Puissance4 {
private:
    vector<vector<char>> grille;

public:
    Puissance4() {
        grille.resize(LIGNES, vector<char>(COLONNES, '.'));
    }

    void afficher() const {
        cout << "\n";

        for (int i = 0; i < LIGNES; i++) {
            cout << "| ";
            for (int j = 0; j < COLONNES; j++) {
                cout << grille[i][j] << " | ";
            }
            cout << endl;
        }

        cout << "-----------------------------\n";
        cout << "  1   2   3   4   5   6   7\n\n";
    }

    bool jouer(int colonne, char joueur) {
        if (colonne < 0 || colonne >= COLONNES)
            return false;

        for (int i = LIGNES - 1; i >= 0; i--) {
            if (grille[i][colonne] == '.') {
                grille[i][colonne] = joueur;
                return true;
            }
        }

        return false;
    }

    bool victoire(char joueur) const {
        for (int i = 0; i < LIGNES; i++) {
            for (int j = 0; j < COLONNES; j++) {

                // Alignement horizontal
                if (j + 3 < COLONNES &&
                    grille[i][j] == joueur &&
                    grille[i][j+1] == joueur &&
                    grille[i][j+2] == joueur &&
                    grille[i][j+3] == joueur)
                    return true;

                // Alignement vertical
                if (i + 3 < LIGNES &&
                    grille[i][j] == joueur &&
                    grille[i+1][j] == joueur &&
                    grille[i+2][j] == joueur &&
                    grille[i+3][j] == joueur)
                    return true;

                // Diagonale descendante
                if (i + 3 < LIGNES && j + 3 < COLONNES &&
                    grille[i][j] == joueur &&
                    grille[i+1][j+1] == joueur &&
                    grille[i+2][j+2] == joueur &&
                    grille[i+3][j+3] == joueur)
                    return true;

                // Diagonale montante
                if (i + 3 < LIGNES && j - 3 >= 0 &&
                    grille[i][j] == joueur &&
                    grille[i+1][j-1] == joueur &&
                    grille[i+2][j-2] == joueur &&
                    grille[i+3][j-3] == joueur)
                    return true;
            }
        }

        return false;
    }

    bool grillePleine() const {
        for (int j = 0; j < COLONNES; j++) {
            if (grille[0][j] == '.')
                return false;
        }

        return true;
    }
};

class Jeu {
private:
    int scoreX = 0;
    int scoreO = 0;
    int matchsNuls = 0;

    int demanderColonne() {
        int colonne;

        while (true) {
            cout << "Choisissez une colonne (1-7) : ";

            if (cin >> colonne && colonne >= 1 && colonne <= 7)
                return colonne - 1;

            cout << "Choix invalide, recommencez.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    void afficherScores() const {
        cout << "\n===== SCORES =====\n";
        cout << "Joueur X : " << scoreX << endl;
        cout << "Joueur O : " << scoreO << endl;
        cout << "Matchs nuls : " << matchsNuls << endl;
        cout << "=================\n";
    }

    void lancerPartie() {
        Puissance4 jeu;
        char joueur = 'X';

        while (true) {
            jeu.afficher();

            cout << "Tour du joueur " << joueur << endl;
            int colonne = demanderColonne();

            if (!jeu.jouer(colonne, joueur)) {
                cout << "Cette colonne est pleine !\n";
                continue;
            }

            if (jeu.victoire(joueur)) {
                jeu.afficher();
                cout << "Le joueur " << joueur << " a gagne !\n";

                if (joueur == 'X')
                    scoreX++;
                else
                    scoreO++;

                break;
            }

            if (jeu.grillePleine()) {
                jeu.afficher();
                cout << "Match nul !\n";
                matchsNuls++;
                break;
            }

            joueur = (joueur == 'X') ? 'O' : 'X';
        }
    }

public:
    void menu() {
        int choix;

        do {
            cout << "\n===== PUISSANCE 4 =====\n";
            cout << "1. Nouvelle partie\n";
            cout << "2. Voir les scores\n";
            cout << "3. Quitter\n";
            cout << "Votre choix : ";

            if (!(cin >> choix)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choix = 0;
            }

            switch (choix) {
                case 1:
                    lancerPartie();
                    break;

                case 2:
                    afficherScores();
                    break;

                case 3:
                    cout << "Merci d'avoir joue !\n";
                    break;

                default:
                    cout << "Choix invalide.\n";
            }

        } while (choix != 3);
    }
};

int main() {
    Jeu puissance4;
    puissance4.menu();

    return 0;
}