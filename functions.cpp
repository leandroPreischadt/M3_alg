#include <iostream>
#include <fstream>
#include <random>
#include <sstream>
#include <vector>

#define NUM_FILES 5

using namespace std;

char read_answer()
{
    string answer;
    while (getline(cin, answer))
    {
        if (answer.size() == 1 && answer[0] >= 'a' && answer[0] <= 'd')
        {
            return answer[0];
        }
        cout << "Digite uma letra minúscula entre a e d: ";
    }
    return ' '; // A entrada foi encerrada.
}

int score(char user_choice, char correct)
{

    if (user_choice == correct)
    {
        cout << "Você acertou!" << endl;

        return 1;
    }

    cout << "Você errou!" << endl;
    return 0;
}

string pick_file(const vector<string> &films, int index_films[], int num_files)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, num_files - 1);

    int sorted;

    while (true)
    {
        sorted = dist(gen);

        if (sorted == index_films[sorted])
        {
            continue;
        }

        index_films[sorted] = sorted;

        return films[sorted];
    }
}

void index_films_organizer(int index_films[], int num_files)
{

    for (int i = 0; i < num_files; i++)
    {
        index_films[i] = -1;
    }
}


bool read_file(string movie_name, int &user_score, int &total_questions)
{
    ifstream file(movie_name);
    if (!file)
    {
        cout << "Não foi possível abrir " << movie_name << endl;
        return false;
    }

    string question, options[4], line;
    while (getline(file, question))
    {
        for (int i = 0; i < 4; i++)
        {
            getline(file, options[i]);
        }
        getline(file, line); // Linha em branco antes do gabarito.
        getline(file, line);
        istringstream answer_key(line);
        string label;
        char correct;
        if (!file || !(answer_key >> label >> correct) || label != "Resposta:" ||
            correct < 'a' || correct > 'd')
        {
            cout << "Confira o formato da pergunta em " << movie_name << endl;
            return false;
        }

        cout << endl << question << endl;
        for (int i = 0; i < 4; i++)
        {
            cout << options[i] << endl;
        }
        cout << "Escolha a resposta entre a e d: ";
        char answer = read_answer();
        if (!cin)
        {
            return false;
        }
        user_score += score(answer, correct);
        total_questions++;
    }
    return true;
}

void add_question(const vector<string> &films)
{
    cout << "Escolha o arquivo da pergunta:" << endl;
    for (int i = 0; i < NUM_FILES; i++)
    {
        cout << i + 1 << " - " << films[i] << endl;
    }

    string choice;
    getline(cin, choice);
    if (choice.size() != 1 || choice[0] < '1' || choice[0] >= '1' + NUM_FILES)
    {
        cout << "Arquivo invalido." << endl;
        return;
    }
    string movie_name = films[choice[0] - '1'];

    string question, options[4];
    cout << "Digite a pergunta: ";
    if (!getline(cin, question) || question.empty())
    {
        cout << "A pergunta ficou vazia." << endl;
        return;
    }
    for (int i = 0; i < 4; i++)
    {
        cout << "Alternativa " << char('a' + i) << ": ";
        if (!getline(cin, options[i]) || options[i].empty())
        {
            cout << "A alternativa ficou vazia." << endl;
            return;
        }
    }
    cout << "Qual e a letra correta? ";
    char correct = read_answer();
    if (!cin)
    {
        return;
    }

    // Alguns arquivos do projeto terminam logo depois da última resposta.
    ifstream previous(movie_name, ios::binary | ios::ate);
    bool needs_newline = false;
    if (previous.tellg() > 0)
    {
        previous.seekg(-1, ios::end);
        needs_newline = previous.get() != '\n';
    }
    previous.close();

    ofstream file(movie_name, ios::app);
    if (needs_newline)
    {
        file << endl;
    }
    file << question << endl;
    for (int i = 0; i < 4; i++)
    {
        file << char('a' + i) << ") " << options[i] << endl;
    }
    file << endl << "Resposta: " << correct << ") " << options[correct - 'a'] << endl;
    file.close();
    if (file)
    {
        cout << "Pergunta salva!" << endl;
    }
    else
    {
        cout << "Nao foi possivel salvar a pergunta." << endl;
    }
}

struct Player
{
    string name;
    int points;
};

void score_marker(string score_file, int user_score, string user_name)
{
    vector<Player> ranking;
    ifstream input(score_file);
    string line;
    while (getline(input, line))
    {
        if (line.empty())
        {
            continue;
        }
        size_t pos = line.rfind(':');
        Player player;
        if (pos == string::npos || !(istringstream(line.substr(pos + 1)) >> player.points))
        {
            cout << "Confira o formato do ranking em " << score_file << endl;
            return;
        }
        player.name = line.substr(0, pos);
        ranking.push_back(player);
    }
    input.close();

    ranking.push_back({user_name, user_score});
    // Quem já estava no ranking fica na frente em caso de empate.
    for (size_t i = 1; i < ranking.size(); i++)
    {
        Player player = ranking[i];
        size_t j = i;
        while (j > 0 && ranking[j - 1].points < player.points)
        {
            ranking[j] = ranking[j - 1];
            j--;
        }
        ranking[j] = player;
    }

    ofstream output(score_file);
    for (const Player &player : ranking)
    {
        output << player.name << ": " << player.points << endl;
    }
    output.close();
    if (!output)
    {
        cout << "Nao foi possivel salvar o ranking." << endl;
    }
}
