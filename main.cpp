#include "functions.cpp"

using namespace std;

int main()
{
    vector<string> films = {"marvel.txt", "theLordOfTheRings.txt", "theImitationGame.txt", "spiderMan.txt", "backToTheFuture.txt"};

    cout << "Bem vindo ao Quiz sobre filmes" << endl;
    cout << "Acerte as perguntas e acumule pontos" << endl;

    string choice;
    do
    {
        cout << endl << "1 - Jogar" << endl;
        cout << "2 - Adicionar pergunta" << endl;
        cout << "0 - Sair" << endl;
        cout << "Escolha uma opção: ";
        if (!getline(cin, choice) || choice == "0")
        {
            return 0;
        }
        if (choice == "2")
        {
            add_question(films);
        }
        else if (choice != "1")
        {
            cout << "Opção inválida." << endl;
        }
    } while (choice != "1");

    string user_name;
    cout << "Escreva seu nome: ";
    if (!getline(cin, user_name) || user_name.empty())
    {
        return 0;
    }
    cout << "Boa sorte" << endl;

    int index_films[NUM_FILES];
    index_films_organizer(index_films, NUM_FILES);
    int user_score = 0;
    int total_questions = 0;
    for (int i = 0; i < NUM_FILES; i++)
    {
        string film_sorted = pick_file(films, index_films, NUM_FILES);
        if (!read_file(film_sorted, user_score, total_questions))
        {
            return 0;
        }
    }

    cout << endl << "Acabou as perguntas" << endl;
    cout << "Jogador: " << user_name << endl;
    cout << "Pontuacao: " << user_score << "/" << total_questions << endl;
    score_marker("score.txt", user_score, user_name);

    return 0;
}
