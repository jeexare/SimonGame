#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <vector>
using std::vector;

class Model : public QObject
{
    Q_OBJECT

private:
    bool isPlaying;
    bool wonGame;
    bool lostGame;
    bool isPlayerTurn;
    vector<int> sequence;
    int progress;
    int buttonCount;

public:
    explicit Model(QObject *parent = nullptr);

signals:
    /**
     * @brief startGame is emitted everytime the game starts
     * @param sequence the sequence for this game
     */
    void startGame(std::vector<int> sequence);

    /**
     * @brief hasWon is emitted when the player wins the game
     */
    void hasWon();

    /**
     * @brief hasLost is emitted when the player loses the game
     */
    void hasLost();

    /**
     * @brief progressChanged is emmited when the progress changes
     * @param currentProgress between 0-99
     */
    void progressChanged(int currentProgress);

    /**
     * @brief playSequence emitted when it's time to play the sequence
     */
    void playSequence();

    /**
     * @brief playersTurn emitted when it's player's turn
     */
    void playersTurn();
};

#endif // MODEL_H
