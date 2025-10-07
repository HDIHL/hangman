
#include <iostream>   
#include <fstream>    
#include <vector>     
#include <string>     
#include <ctime>      
#include <cctype>     

using namespace std;


vector<string> loadWords(const string& filename) {
    vector<string> words;              // динамическое хранилище слов.
    ifstream file(filename);
    if (!file) {
        cout << "Cannot open file: " << filename << endl;
        return words;
    }

    string line;

    while (getline(file, line)) {      // метод чтения из файла, используется getline, чтобы считать целую строку.
        if (!line.empty())             // проверка, что строка не пустая.
            words.push_back(line);     // метод добавления элемента в вектор.
    }

    file.close();
    return words;
}


void displayHangman(int wrongAttempts) { // визуализация виселицы.
    cout << "  _______\n";
    cout << " |       |\n";
    cout << (wrongAttempts >= 1 ? " O       |\n" : "         |\n");

    if (wrongAttempts == 2) cout << " |       |\n";
    else if (wrongAttempts == 3) cout << "/|       |\n";
    else if (wrongAttempts >= 4) cout << "/|\\      |\n";
    else cout << "         |\n";

    if (wrongAttempts == 5) cout << "/        |\n";
    else if (wrongAttempts >= 6) cout << "/ \\      |\n";
    else cout << "         |\n";

    cout << "         |\n";
    cout << "=========\n";
}


int main() {
    cout << "welcome to Hangman\n";

    vector<string> words = loadWords("words.txt");    // список слов в зашифрованном виде.  
    if (words.empty()) {
        cout << "error. no words to play with." << endl;
        return 0;
    }

    srand(static_cast<unsigned int>(time(nullptr)));  // генератора случайных чисел (srand + time).

    string word = words[rand() % words.size()];       // случайный выбор слова из списка.

    string guessed(word.size(), '_');

    vector<char> lettersGuessed;                      // использование вектора для хранения уже введённых букв.

    int wrongAttempts = 0;
    const int maxAttempts = 6;


    while (wrongAttempts < maxAttempts && guessed != word) {
        displayHangman(wrongAttempts);                // вызов подфункции (инкапсуляция), логика висилицы вынесена в отдельную функцию.

        cout << "\nword: ";
        for (char c : guessed) cout << c << " ";

        cout << "\nletters guessed: ";
        for (char c : lettersGuessed) cout << c << " ";

        cout << "\nenter a letter: ";
        string input;
        getline(cin, input);

        if (input.empty()) continue;                   // проверка на пустой ввод.
        char guess = tolower(input[0]);                // обработка символов (tolower), для работы с буквами без учёта регистра.

        bool alreadyGuessed = false;                   // проверка на повторный ввод буквы ранее (линейный поиск).
        for (char c : lettersGuessed) {
            if (c == guess) {
                alreadyGuessed = true;
                break;
            }
        }

        if (alreadyGuessed) {
            cout << "you already guessed that letter\n";
            continue;
        }

        lettersGuessed.push_back(guess);                   // добавление элемента в контейнер vector(динамически изменяет размер и удобен для добавления элементов).

        bool correct = false;                              // перебор элементов строки по индексу.
        for (size_t i = 0; i < word.size(); ++i) {
            if (tolower(word[i]) == guess) {
                guessed[i] = word[i];
                correct = true;
            }
        }

        if (!correct) {
            wrongAttempts++;
            cout << "wrong letter\n";
        }
        else {
            cout << "correct\n";
        }
    }


    displayHangman(wrongAttempts);
    if (guessed == word)
        cout << "you win\nyou guessed the word: " << word << endl;
    else
        cout << "game over. the word was: " << word << endl;

    return 0;
}

















