// gameLogic.h
#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <iostream>
#include <deque>
#include <vector>
#include <random>
#include <atomic>
#include <memory>
#include <chrono>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <thread>
#endif

using namespace std;

inline void sleep_ms(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    this_thread::sleep_for(chrono::milliseconds(ms));
#endif
}

/**
 * @brief Represents snapshot of an individual player's snake state.
 */
struct PlayerState {
    deque<pair<int, int>> snake;    ///< Snake body segments
    int snakeLength{0};              ///< Current length of snake
    int score{0};                    ///< Current player score
    bool alive{true};                ///< Life status of snake
};

/**
 * @brief Immutable snapshot of the game state at a specific point in time.
 */
struct GameState {
    vector<vector<int>> board;      ///< 2D grid representing the game board
    int rows{0};                     ///< Number of rows in the board
    int cols{0};                     ///< Number of columns in the board
    bool gameOver{false};            ///< Game over flag
    int losingPlayer{-1};            ///< Index of player who lost (-1 = none, 2 = tie)
    pair<int, int> food;            ///< Current food position
    bool foodExists{false};          ///< Whether food is present on the board
    vector<PlayerState> players;    ///< Collection of player states
};

// ============================================================================
// FORWARD DECLARATIONS
// ============================================================================

class Board;
class Snake;
class FoodManager;
class CollisionDetector;
class DirectionController;

// ============================================================================
// ENUMERATIONS
// ============================================================================

/**
 * @brief Represents movement directions for the snake.
 */
enum Direction { 
    UP = 0, 
    DOWN = 1, 
    LEFT = 2, 
    RIGHT = 3, 
    NONE = 4 
};

/**
 * @brief Represents different types of cells on the game board.
 */
enum CellType { 
    EMPTY = 0, 
    SNAKE1 = 1, 
    FOOD = 2, 
    WALL = 3,
    SNAKE2 = 4
};

// ============================================================================
// BOARD MANAGEMENT
// ============================================================================

class Board {
private:
    vector<vector<int>> grid;
    int rows;
    int cols;

public:
    void initialize(int rows, int cols) {
        this->rows = rows;
        this->cols = cols;
        grid = vector<vector<int>>(rows, vector<int>(cols, EMPTY));
    }

    bool isInBounds(int r, int c) const {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }

    int getCellType(int r, int c) const {
        if (!isInBounds(r, c)) return WALL;
        return grid[r][c];
    }

    void setCellType(int r, int c, int cellType) {
        if (isInBounds(r, c)) {
            grid[r][c] = cellType;
        }
    }

    vector<pair<int, int>> getEmptyCells() const {
        vector<pair<int, int>> emptyCells;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == EMPTY) {
                    emptyCells.push_back({r, c});
                }
            }
        }
        return emptyCells;
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    const vector<vector<int>>& getGrid() const { return grid; }
};

// ============================================================================
// SNAKE MANAGEMENT
// ============================================================================

class Snake {
private:
    deque<pair<int, int>> body;
    int growthPending;
    int cellType;

public:
    Snake() : growthPending(0), cellType(SNAKE1) {}

    void initialize(pair<int, int> startPos, int length, Direction direction, Board& board, int type = SNAKE1) {
        body.clear();
        growthPending = 0;
        cellType = type;
        
        int startRow = startPos.first;
        int startCol = startPos.second;
        
        for (int i = 0; i < length; i++) {
            int r = startRow;
            int c = startCol;
            
            switch (direction) {
                case RIGHT: c -= i; break;
                case LEFT:  c += i; break;
                case UP:    r += i; break;
                case DOWN:  r -= i; break;
                case NONE:  break;
            }
            
            body.push_back({r, c});
            board.setCellType(r, c, cellType);
        }
    }

    void move(pair<int, int> newHead, Board& board) {
        body.push_front(newHead);
        board.setCellType(newHead.first, newHead.second, cellType);
        
        if (growthPending > 0) {
            growthPending--;
        } else {
            pair<int, int> tail = body.back();
            body.pop_back();
            board.setCellType(tail.first, tail.second, EMPTY);
        }
    }

    void grow(int amount = 1) {
        growthPending += amount;
    }

    bool checkSelfCollision(pair<int, int> pos) const {
        for (size_t i = 1; i < body.size(); i++) {
            if (body[i] == pos) return true;
        }
        return false;
    }

    bool checkBodyCollision(pair<int, int> pos) const {
        for (size_t i = 0; i < body.size(); i++) {
            if (body[i] == pos) return true;
        }
        return false;
    }

    pair<int, int> getHead() const { return body.front(); }
    const deque<pair<int, int>>& getBody() const { return body; }
    size_t getLength() const { return body.size(); }
    bool hasPendingGrowth() const { return growthPending > 0; }
    int getCellType() const { return cellType; }
};

// ============================================================================
// FOOD MANAGEMENT
// ============================================================================

class FoodManager {
private:
    pair<int, int> position;
    bool exists;
    mt19937& rng;

public:
    FoodManager(mt19937& rng) : exists(false), rng(rng) {}

    void placeRandom(Board& board) {
        vector<pair<int, int>> emptyCells = board.getEmptyCells();
        
        if (emptyCells.empty()) {
            exists = false;
            return;
        }
        
        uniform_int_distribution<int> dist(0, static_cast<int>(emptyCells.size()) - 1);
        int idx = dist(rng);
        position = emptyCells[idx];
        board.setCellType(position.first, position.second, FOOD);
        exists = true;
    }

    void remove(Board& board) {
        if (exists) {
            board.setCellType(position.first, position.second, EMPTY);
            exists = false;
        }
    }

    pair<int, int> getPosition() const { return position; }
    bool isPresent() const { return exists; }
};

// ============================================================================
// COLLISION DETECTION
// ============================================================================

class CollisionDetector {
public:
    static bool isOutOfBounds(pair<int, int> pos, const Board& board) {
        return !board.isInBounds(pos.first, pos.second);
    }

    static bool isWall(pair<int, int> pos, const Board& board) {
        return board.getCellType(pos.first, pos.second) == WALL;
    }

    static bool isFood(pair<int, int> pos, const FoodManager& foodManager) {
        return foodManager.isPresent() && pos == foodManager.getPosition();
    }
};

// ============================================================================
// DIRECTION CONTROL
// ============================================================================

class DirectionController {
private:
    Direction current;
    Direction next;
    atomic<int> atomicInput;

public:
    DirectionController() : current(NONE), next(NONE) {
        atomicInput.store(static_cast<int>(NONE), memory_order_relaxed);
    }

    bool isValidChange(Direction newDir) const {
        if (current == UP && newDir == DOWN) return false;
        if (current == DOWN && newDir == UP) return false;
        if (current == LEFT && newDir == RIGHT) return false;
        if (current == RIGHT && newDir == LEFT) return false;
        return true;
    }

    void setInput(Direction dir) {
        atomicInput.store(static_cast<int>(dir), memory_order_release);
    }

    void processInput() {
        int dirValue = atomicInput.exchange(static_cast<int>(NONE), memory_order_acquire);
        Direction inputDir = static_cast<Direction>(dirValue);
        
        if (inputDir != NONE && isValidChange(inputDir)) {
            next = inputDir;
        }
        
        current = next;
    }

    pair<int, int> getNextPosition(pair<int, int> currentPos) const {
        int newRow = currentPos.first;
        int newCol = currentPos.second;
        
        switch (current) {
            case UP:    newRow--; break;
            case DOWN:  newRow++; break;
            case LEFT:  newCol--; break;
            case RIGHT: newCol++; break;
            case NONE:  break;
        }
        return {newRow, newCol};
    }

    void initialize(Direction initialDir) {
        current = initialDir;
        next = initialDir;
    }

    Direction getCurrent() const { return current; }
};

// ============================================================================
// STATE PUBLISHER
// ============================================================================

class StatePublisher {
private:
    shared_ptr<const GameState> currentState;

public:
    StatePublisher() {
        atomic_store(&currentState, shared_ptr<const GameState>(make_shared<GameState>()));
    }

    void publish(const Board& board, const vector<Snake>& snakes, const vector<int>& scores,
                 const FoodManager& foodManager, bool gameOver, int losingPlayer = -1) {
        auto newState = make_shared<GameState>();
        newState->rows = board.getRows();
        newState->cols = board.getCols();
        newState->gameOver = gameOver;
        newState->losingPlayer = losingPlayer;
        newState->food = foodManager.getPosition();
        newState->foodExists = foodManager.isPresent();
        newState->board = board.getGrid();
        
        newState->players.resize(snakes.size());
        for (size_t i = 0; i < snakes.size(); i++) {
            newState->players[i].snake = snakes[i].getBody();
            newState->players[i].snakeLength = static_cast<int>(snakes[i].getLength());
            newState->players[i].score = (i < scores.size()) ? scores[i] : 0;
            newState->players[i].alive = true;
        }
        
        atomic_store(&currentState, shared_ptr<const GameState>(newState));
    }

    shared_ptr<const GameState> getState() const {
        return atomic_load(&currentState);
    }
};

// ============================================================================
// MAIN GAME LOGIC
// ============================================================================

class SnakeGameLogic {
private:
    Board board;
    vector<Snake> snakes;
    vector<unique_ptr<DirectionController>> directionControllers;
    vector<int> scores;
    FoodManager foodManager;
    StatePublisher statePublisher;
    
    mt19937 rng;
    int pointsPerFood;
    bool gameOver;
    int losingPlayer;

public:
    SnakeGameLogic() : foodManager(rng), pointsPerFood(10), gameOver(false), losingPlayer(-1) {
        auto seed = chrono::high_resolution_clock::now().time_since_epoch().count();
        rng.seed(static_cast<unsigned int>(seed));
    }

    /**
     * @brief Initializes multiplayer game (2 snakes).
     */
    void initializeBoard(int rows, int cols, int startingLength, 
                        int pointsPerFood, Direction initialDirection,
                        int numSnakes = 2) {
        this->pointsPerFood = pointsPerFood;
        gameOver = false;
        losingPlayer = -1;
        
        board.initialize(rows, cols);

        snakes.clear();
        directionControllers.clear();
        scores.clear();

        snakes.resize(numSnakes);
        for (int i = 0; i < numSnakes; i++) {
            directionControllers.push_back(unique_ptr<DirectionController>(new DirectionController()));
        }
        scores.assign(numSnakes, 0);
        
        // Player 1 (Arrow keys) starting position & direction
        directionControllers[0]->initialize(initialDirection);
        pair<int, int> startPos1 = {rows / 3, cols / 2};
        snakes[0].initialize(startPos1, startingLength, initialDirection, board, SNAKE1);

        // Player 2 (WASD keys) starting position & direction
        if (numSnakes >= 2) {
            directionControllers[1]->initialize(initialDirection);
            pair<int, int> startPos2 = {(2 * rows) / 3, cols / 2};
            snakes[1].initialize(startPos2, startingLength, initialDirection, board, SNAKE2);
        }
        
        foodManager.placeRandom(board);
        statePublisher.publish(board, snakes, scores, foodManager, gameOver, losingPlayer);
    }

    void setDirection(Direction newDir, size_t playerIndex = 0) {
        if (playerIndex < directionControllers.size()) {
            directionControllers[playerIndex]->setInput(newDir);
        }
    }

    bool update() {
        if (gameOver) {
            return false;
        }

        for (size_t i = 0; i < snakes.size(); i++) {
            directionControllers[i]->processInput();
            pair<int, int> newHead = directionControllers[i]->getNextPosition(snakes[i].getHead());
            
            // Check wall and out-of-bounds collision
            if (CollisionDetector::isOutOfBounds(newHead, board) || 
                CollisionDetector::isWall(newHead, board) ||
                snakes[i].checkSelfCollision(newHead)) {
                gameOver = true;
                losingPlayer = static_cast<int>(i);
                statePublisher.publish(board, snakes, scores, foodManager, gameOver, losingPlayer);
                return false;
            }

            // Check inter-snake body collision
            for (size_t j = 0; j < snakes.size(); j++) {
                if (i != j && snakes[j].checkBodyCollision(newHead)) {
                    gameOver = true;
                    losingPlayer = static_cast<int>(i);
                    statePublisher.publish(board, snakes, scores, foodManager, gameOver, losingPlayer);
                    return false;
                }
            }

            // Handle food collision
            if (CollisionDetector::isFood(newHead, foodManager)) {
                snakes[i].grow();
                scores[i] += pointsPerFood;
                foodManager.remove(board);
            }

            // Move snake
            snakes[i].move(newHead, board);
        }

        if (!foodManager.isPresent()) {
            foodManager.placeRandom(board);
        }

        statePublisher.publish(board, snakes, scores, foodManager, gameOver, losingPlayer);
        return true;
    }

    shared_ptr<const GameState> getGameState() const {
        return statePublisher.getState();
    }

    int getRows() const { return statePublisher.getState()->rows; }
    int getCols() const { return statePublisher.getState()->cols; }
    bool isGameOver() const { return statePublisher.getState()->gameOver; }

    static Direction getDirectionUp() { return UP; }
    static Direction getDirectionDown() { return DOWN; }
    static Direction getDirectionLeft() { return LEFT; }
    static Direction getDirectionRight() { return RIGHT; }
};

#endif // GAMELOGIC_H
