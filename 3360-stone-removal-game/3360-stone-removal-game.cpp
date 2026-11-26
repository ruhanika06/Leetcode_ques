class Solution {
public:
    bool canAliceWin(int n) {
        int stones = 10;
        bool aliceTurn = true;

        // Continue while the current player can make a move
        while (stones > 0 && n >= stones) {
            n -= stones;

            // Reduce stones required for the next turn
            stones--;

            // Switch to the other player
            aliceTurn = !aliceTurn;
        }

        // The player whose turn it is cannot move and loses
        return !aliceTurn;
    }
};