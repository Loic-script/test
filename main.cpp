#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <random>
#include <iostream>

using namespace std;
using namespace sf;

// Chemins des ressources

string assetPath = "E:/Loïc/ESTI/L2/C++/SFML_Project/assets/";
string fontPath = "E:/Loïc/ESTI/L2/C++/SFML_Project/bin/Debug/font.ttf";

// Dimensions de la fenêtre
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Taille des cartes
const int CARD_SIZE = 100;

// Espacement entre les cartes
const int CARD_SPACING = 10;

// Variables globales
int timeLeft = 60; // Temps initial
int score = 0;     // Score initial
bool gameStarted = false, gameWon = false, gameLost = false;
bool isWaiting = false;


struct Button {
    RectangleShape shape;
    Text text;
    Color normalColor = Color::Blue;
    Color hoverColor = Color::Cyan;
};



Button restartButton; // Bouton pour recommencer
Texture backgroundTexture;
Sprite backgroundSprite;
Clock flipClock;
Font font;
Text timerText, scoreText, winText, loseText;

// Cartes
vector<Texture> cardTextures;
vector<RectangleShape> cards;
vector<int> cardIndices;
vector<bool> cardFlipped;
vector<int> openCards;

// Polices et textes


// Fenêtre
RenderWindow window(VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Jeu de Mémoire");

// Fonction pour charger les textures des cartes
void loadCardTextures() {
    vector<string> imageFiles = {
        assetPath + "0.jpg",
        assetPath + "1.jpg",
        assetPath + "2.jpg",
        assetPath + "3.jpg",
        assetPath + "4.jpg",
        assetPath + "5.jpg",
        assetPath + "6.jpg",
        assetPath + "7.jpg"
    };

    for (const string& file : imageFiles) {
        Texture texture;
        if (!texture.loadFromFile(file)) {
            cerr << "Erreur de chargement de la texture : " << file << endl;
            exit(-1);
        }
        cardTextures.push_back(texture);
    }

    // Charger la face cachée
    Texture hiddenTexture;
    if (!hiddenTexture.loadFromFile(assetPath + "hideface.jpg")) {
        cerr << "Erreur de chargement de la texture face cachée" << endl;
        exit(-1);
    }
    cardTextures.push_back(hiddenTexture);
}

// Initialiser les cartes
void initializeCards() {
    cardIndices.clear();
    cardFlipped.clear();
    cards.clear();

    // Créer une liste d'indices avec des paires
    for (int i = 0; i < 8; ++i) {
        cardIndices.push_back(i);
        cardIndices.push_back(i);
    }
    // Dans initializeCards(), après avoir créé les cartes :
    for (auto& card : cards) {
        card.setFillColor(Color(255, 255, 255, 200));  // Blanc semi-transparent
    }

    // Mélanger les indices
    random_device rd;
    mt19937 g(rd());
    shuffle(cardIndices.begin(), cardIndices.end(), g);

    // Calculer la position de départ centrée
    int rows = 4, cols = 4;
    int totalWidth = cols * CARD_SIZE + (cols - 1) * CARD_SPACING;
    int startX = (WINDOW_WIDTH - totalWidth) / 2;

    // Créer les formes des cartes
    for (int i = 0; i < rows * cols; ++i) {
        RectangleShape card(Vector2f(CARD_SIZE, CARD_SIZE));
        int x = startX + ((i % cols) * (CARD_SIZE + CARD_SPACING));
        int y = 100 + ((i / cols) * (CARD_SIZE + CARD_SPACING));
        card.setPosition(x, y);
        card.setTexture(&cardTextures.back()); // Face cachée par défaut
        cards.push_back(card);
        cardFlipped.push_back(false);
    }
}

// Afficher l'écran de démarrage
void showStartScreen() {
    Text startText("Appuyez sur ESPACE pour commencer", font, 30);
    startText.setFillColor(Color::White);
    startText.setPosition(200, 300);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Space) {
                gameStarted = true;
                return;
            }
        }

        window.clear(Color::Black);
        window.draw(startText);
        window.display();
    }
}

// Réinitialiser le jeu
void resetGame() {
    timeLeft = 60;
    score = 0;
    gameStarted = true;
    gameWon = false;
    gameLost = false;
    openCards.clear();
    initializeCards();
    timerText.setString("Temps: 60");
    // Réinitialiser le texte du score
    scoreText.setString("Score : 0");
}

// Mettre à jour le chronomètre
void updateTimer() {
    if (timeLeft > 0) {
        timeLeft--; // Réduire le temps restant
        string timerStr = "Temps restant : " + to_string(timeLeft) + "s";
        timerText.setString(timerStr); // Mettre à jour le texte du chronomètre
    } else {
        gameLost = true; // Déclarer une défaite si le temps est écoulé
    }
}

// Boucle principale
int main() {
    // Charger la police
    if (!font.loadFromFile(fontPath)) {
        cerr << "Erreur de chargement de la police" << endl;
        return -1;
    }

    // Dans le main(), après avoir chargé la police
    if (!backgroundTexture.loadFromFile("E:/Loïc/ESTI/L2/C++/SFML_Project/assets/fond.jpg")) {
        cerr << "Erreur de chargement de l'image de fond" << endl;
        return -1;
    }
    backgroundSprite.setTexture(backgroundTexture);

    // Ajustez la taille de l'image pour qu'elle remplisse la fenêtre
    float scaleX = float(WINDOW_WIDTH) / backgroundTexture.getSize().x;
    float scaleY = float(WINDOW_HEIGHT) / backgroundTexture.getSize().y;
    backgroundSprite.setScale(scaleX, scaleY);

    // Initialiser les textes
    timerText.setFont(font);
    timerText.setCharacterSize(24);
    timerText.setFillColor(Color::White);
    timerText.setPosition(10, 10);

    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(10, 50);

    winText.setFont(font);
    winText.setCharacterSize(40);
    winText.setFillColor(Color::Green);
    winText.setStyle(Text::Bold);

    loseText.setFont(font);
    loseText.setCharacterSize(40);
    loseText.setFillColor(Color::Red);
    loseText.setStyle(Text::Bold);

    // Configurer le bouton "Recommencer"
    restartButton.shape.setSize(Vector2f(200, 50));
    restartButton.shape.setPosition(300, 400);
    restartButton.text.setFont(font);
    restartButton.text.setString("Recommencer");
    restartButton.text.setCharacterSize(24);
    restartButton.text.setFillColor(Color::White);

    // Dans l'initialisation des textes :
    timerText.setFillColor(Color::Black);
    scoreText.setFillColor(Color::Black);
    winText.setFillColor(Color::Yellow);  // Plus visible sur fond coloré
    loseText.setFillColor(Color::Yellow);

    // Pour le bouton Recommencer :
    restartButton.shape.setSize(Vector2f(300, 60));
    restartButton.shape.setPosition(WINDOW_WIDTH/2 - 150, 350);
    restartButton.shape.setFillColor(Color(0, 100, 200));
    restartButton.text.setString("Recommencer");
    restartButton.text.setFont(font);
    restartButton.text.setCharacterSize(30);
    restartButton.text.setFillColor(Color::White);
    FloatRect textRect = restartButton.text.getLocalBounds();
    restartButton.text.setOrigin(textRect.left + textRect.width/2.0f,
                              textRect.top + textRect.height/2.0f);
    restartButton.text.setPosition(WINDOW_WIDTH/2, 380);

    // Charger les textures des cartes
    loadCardTextures();

    gameStarted = true;  // Le jeu commence immédiatement

    // Initialiser les cartes
    initializeCards();

    // Boucle principale
    Clock clock;
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }



            if (gameStarted && !gameWon && !gameLost && !isWaiting) {
                if (event.type == Event::MouseButtonPressed) {
                    Vector2i mousePos = Mouse::getPosition(window);

                    for (size_t i = 0; i < cards.size(); ++i) {
                        if (cards[i].getGlobalBounds().contains(mousePos.x, mousePos.y)
                            && !cardFlipped[i]
                            && openCards.size() < 2) {
                            cardFlipped[i] = true;
                            openCards.push_back(i);

                            // Si deux cartes sont retournées
                            if (openCards.size() == 2) {
                                isWaiting = true;
                                flipClock.restart();

                                // Vérifier si les cartes correspondent
                                if (cardIndices[openCards[0]] != cardIndices[openCards[1]]) {
                                    score = max(0, score - 5); // Pénalité
                                } else {
                                    score += 20; // Récompense
                                }
                                scoreText.setString("Score : " + to_string(score));
                            }
                        }
                    }
                }
            }

            if (gameWon || gameLost) {
                if (event.type == Event::MouseButtonPressed) {
                    Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
                    if (restartButton.shape.getGlobalBounds().contains(mousePos)) {
                        resetGame();
                    }
                }
            }
        }

        // Retourner les cartes après un délai
        if (isWaiting && flipClock.getElapsedTime().asSeconds() >= 1.0f) {
            // Retourner les cartes si elles ne correspondent pas
            if (cardIndices[openCards[0]] != cardIndices[openCards[1]]) {
                for (int index : openCards) {
                    cardFlipped[index] = false;
                }
            }
            openCards.clear();
            isWaiting = false;

            // Vérifier si toutes les cartes sont trouvées
            if (all_of(cardFlipped.begin(), cardFlipped.end(), [](bool b) { return b; })) {
                gameWon = true;
            }
        }

        // Mettre à jour le chronomètre
        if (clock.getElapsedTime().asSeconds() >= 1 && gameStarted && !gameWon && !gameLost) {
            clock.restart();
            updateTimer();
        }

        // Dessiner tout
        window.clear();

        // Toujours afficher le fond d'écran
        window.draw(backgroundSprite);

        if (!gameWon && !gameLost) {
            // Afficher l'interface de jeu seulement si la partie est en cours
            for (size_t i = 0; i < cards.size(); ++i) {
                cards[i].setTexture(cardFlipped[i] ? &cardTextures[cardIndices[i]] : &cardTextures.back());
                window.draw(cards[i]);
            }
            window.draw(timerText);
            window.draw(scoreText);
        } else {
            // Afficher l'écran de fin
            if (gameWon) {
                winText.setString("Bravo! Vous avez gagné!\nScore: " + to_string(score));
                winText.setPosition(WINDOW_WIDTH/2 - winText.getLocalBounds().width/2, 200);
                window.draw(winText);
            } else {
                loseText.setString("Dommage! Vous avez perdu.\nScore: " + to_string(score));
                loseText.setPosition(WINDOW_WIDTH/2 - loseText.getLocalBounds().width/2, 200);
                window.draw(loseText);
            }

            // Afficher le bouton recommencer
            window.draw(restartButton.shape);
            window.draw(restartButton.text);
        }

        window.display();
    }

    return 0;
}
