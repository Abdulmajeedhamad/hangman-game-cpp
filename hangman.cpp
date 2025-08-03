
#include <iostream>  
#include <ctime>  
#include <string>  

using namespace std;  

struct Hangman {     
    string man[7];  
    int maxAttempts;  

    Hangman() {
        man[0] = " +---+\n |   |\n     |\n     |\n     |\n     |\n==========";
        man[1] = " +---+\n |   |\n O   |\n     |\n     |\n     |\n==========";
        man[2] = " +---+\n |   |\n O   |\n |   |\n     |\n     |\n==========";
        man[3] = " +---+\n |   |\n O   |\n/|   |\n     |\n     |\n==========";
        man[4] = " +---+\n |   |\n O   |\n/|\\  |\n     |\n     |\n==========";
        man[5] = " +---+\n |   |\n O   |\n/|\\  |\n/    |\n     |\n==========";
        man[6] = " +---+\n |   |\n O   |\n/|\\  |\n/ \\  |\n     |\n==========";
        maxAttempts = 6;  
    }  
};  

class HangmanGame { 
private:
    string hiddenWord;
    string guessWord;
    Hangman hangman;
    int attemetps;

public:
    HangmanGame(string words[], int size) {
        srand(time(0));  
        hiddenWord = words[rand() % size];         
        guessWord = string(hiddenWord.length(), '_');  
        attemetps = 0;  
    }  

    void displayHangman() {
        cout << hangman.man[attemetps] << "\n";
    }  

    void displayGuessWord() {
        cout << guessWord << "\n";
    }  

    bool isGameOver() {
        return attemetps >= hangman.maxAttempts || guessWord == hiddenWord;
    }  

    bool guessLetter(char letter) {
        if (hiddenWord.find(letter) != string::npos) {
            for (int i = 0; i < hiddenWord.length(); ++i) {
                if (hiddenWord[i] == letter) {
                    guessWord[i] = letter;
                }
            }
            return true;
        } else {
            ++attemetps;
            return false;
        }
    }  

    string getHiddenWord() {
        return hiddenWord;
    }  

    string getGuessWord() {
        return guessWord;
    }  
};  

int main() {
    string words[] = {"project", "university", "student", "game"};     
    HangmanGame game(words, sizeof(words) / sizeof(words[0]));  

    cout << "Welcome to Hangman!\n";  

    while (!game.isGameOver()) {
        game.displayHangman();  
        game.displayGuessWord();  

        char guess;
        cout << "Enter your guess: ";
        cin >> guess;

        if (!game.guessLetter(guess)) {
            cout << "Wrong guess!\n";
        }
    }  

    if (game.getHiddenWord() == game.getGuessWord()) {
        cout << "You win!\n";
        cout << "The word is: " << game.getHiddenWord() << endl;
    } else {
        cout << "You lost!\n";
        cout << "The word was: " << game.getHiddenWord() << endl;
    }  

    return 0;
}
