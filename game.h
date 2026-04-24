#ifndef GAME_H
#define GAME_H

#include <string>
#include <stdexcept>

struct Node;
struct GameState;
class Card;
class Pile;

/**
 * Skill card type
 * MULTIPLIER: Increases the score multiplier for the next score card
 * HEAD_BUTT: Moves the card at the bottom (tail) of the discard pile to the top (head) of the draw pile
 */
enum SkillCardType {
    MULTIPLIER,
    HEAD_BUTT,
};

/** 
 * Card base class
 * TODO: Add member variables and functions if needed
 */
class Card {
public:
    explicit Card() = default;
    virtual ~Card() = default;
    // Execute card effect, implemented by derived classes. You need to implement the specific effect of the current card type in each derived class
    virtual void play(GameState& game_state) = 0;
};

/** 
 * Score card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class ScoreCard: public Card {
private:
    int point_{};
public:
    explicit ScoreCard(int point);
    void play(GameState &game_state) override;
    ~ScoreCard() override = default;
};

/** 
 * Skill card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class SkillCard: public Card {
private:
    SkillCardType type_{};
public:
    explicit SkillCard(SkillCardType skill_card_type);
    void play(GameState &game_state) override;
    ~SkillCard() override = default;
};

/**
 * Power card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class PowerCard: public Card {
private:
    int plus_count_{};
public:
    explicit PowerCard(int plus_count);
    void play(GameState &game_state) override;
    ~PowerCard() override = default;
};

/** 
 * Linked list node structure
 * TODO: Add or modify member variables and functions as needed
 */
struct Node {
    Card* card{nullptr};
    Node* next{nullptr};
    explicit Node(Card* c=nullptr): card(c), next(nullptr) {}
};

/** 
 * Pile class
 * All three piles (draw pile, discard pile, hand pile) are represented using this class
 * TODO: Modify as needed, add member variables and functions
 */
class Pile {
private:
    int size_;
    Node* head_{};
    Node* tail_{};

public:
    friend void outShuffle(GameState&);
    friend void inShuffle(GameState&);
    friend void oddEvenShuffle(GameState&);
    friend class GameController;

    // Constructor and destructor declarations
    // Please implement them in the later part of the file
    Pile();
    ~Pile();

    // Return pile size
    int size() const {
        return size_;
    }

    // Check if pile is empty
    bool empty() const {
        return size_ == 0;
    }

    // Add a card to the end of the pile
    // This function is used to initialize the pile in main.cpp
    // Please implement this function in the later part of the file
    void appendCard(Card* card);
    // Remove and return card from head; returns nullptr if empty
    Card* popHead();
    // Append an existing node (used by shuffle moves)
    void appendNode(Node* node);
    // Remove and return tail node (used by HeadButt); returns nullptr if empty
    Node* popTailNode();
    // Append a card and return created node (helper)
    Node* appendNew(Card* card);
    // Push a node to head (used by HeadButt)
    void pushHeadNode(Node* node);
};

/**
 * Game state structure
 * Stores current game state information such as discard pile, draw pile, hand pile status, total score, current multiplier, etc.
 * TODO: Add member variables and functions as needed
 */
struct GameState {
    Pile hand_{};            // Hand pile
    Pile draw_pile_{};       // Draw pile
    Pile discard_pile_{};    // Discard pile
    long long total_score{0};
    long long multiplier{1};
    long long power_plus{0};
};

/** 
 * Shuffle function declarations
 * outShuffle: Shuffle the discard pile into the draw pile in order
 * inShuffle: Shuffle the discard pile into the draw pile in reverse order
 * oddEvenShuffle: Separate the discard pile by odd and even positions, with odd positions first and even positions last
 * Please implement these functions in the later part of this file
*/
void outShuffle(GameState &game_state);
void inShuffle(GameState &game_state);
void oddEvenShuffle(GameState &game_state);

/**
 * Game controller class
 * Used to handle game logic
 */
class GameController {
private:
    GameState game_state_;
    // Shuffle function pointer
    void (*shuffle_)(GameState&);
public:
    explicit GameController(int mode);

    // Draw 5 cards from the draw pile to the hand pile
    // This is a function declaration, please implement this function in the later part of the file
    void draw();

    // Play the card_to_play-th card in the hand pile (counting from 1)
    // This is a function declaration, please implement this function in the later part of the file
    void play(int card_to_play);

    // End the current turn, move all cards in the hand pile to the discard pile
    // This is a function declaration, please implement this function in the later part of the file
    void finish();

    // Shuffle in the specified manner
    // This is a function declaration, please implement this function in the later part of the file
    void shuffle();

    // Query current total score
    // This is a function declaration, please implement this function in the later part of the file
    int queryScore();

    // Query draw pile size
    int queryDrawPileSize() const {
        return game_state_.draw_pile_.size();
    }

    // Query hand pile size
    int queryHandSize() const {
        return game_state_.hand_.size();
    }

    // Query discard pile size
    int queryDiscardPileSize() const {
        return game_state_.discard_pile_.size();
    }

    // Get reference to the draw pile
    // Used to load cards in main.cpp
    Pile& drawPile() {
        return game_state_.draw_pile_;
    }
};

// ================= 洗牌函数实现 ===================

/**
 * Shuffle the discard pile into the draw pile in order
 * TODO: Implement this function
 */
void outShuffle(GameState& game_state) {
    // Move all nodes from discard head->tail to draw tail, preserving order
    Pile &src = game_state.discard_pile_, &dst = game_state.draw_pile_;
    if (src.empty()) return;
    // Attach list
    if (dst.empty()) {
        dst.head_ = src.head_;
        dst.tail_ = src.tail_;
    } else {
        dst.tail_->next = src.head_;
        dst.tail_ = src.tail_;
    }
    dst.size_ += src.size_;
    // clear src
    src.head_ = src.tail_ = nullptr;
    src.size_ = 0;
}

/**
 * Shuffle the discard pile into the draw pile in reverse order
 * TODO: Implement this function
 */
void inShuffle(GameState& game_state) {
    // Reverse discard and append to draw tail
    Pile &src = game_state.discard_pile_, &dst = game_state.draw_pile_;
    if (src.empty()) return;
    // Reverse the linked list in-place
    Node* prev = nullptr;
    Node* cur = src.head_;
    src.tail_ = src.head_;
    while (cur) {
        Node* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    // prev is new head
    src.head_ = prev;
    // Now same as outShuffle
    if (dst.empty()) {
        dst.head_ = src.head_;
        dst.tail_ = src.tail_; // after reverse, tail_ already set earlier
    } else {
        dst.tail_->next = src.head_;
        dst.tail_ = src.tail_;
    }
    dst.size_ += src.size_;
    src.head_ = src.tail_ = nullptr;
    src.size_ = 0;
}

/**
 * Separate the discard pile by odd and even positions, with odd positions first and even positions last, and shuffle into the draw pile
 * TODO: Implement this function
 */
void oddEvenShuffle(GameState& game_state) {
    Pile &src = game_state.discard_pile_, &dst = game_state.draw_pile_;
    if (src.empty()) return;
    // Split into odd and even lists preserving order
    Node* odd_head=nullptr; Node* odd_tail=nullptr;
    Node* even_head=nullptr; Node* even_tail=nullptr;
    Node* cur = src.head_;
    int idx = 1;
    while (cur) {
        Node* nxt = cur->next;
        cur->next = nullptr;
        if (idx % 2 == 1) {
            if (!odd_head) odd_head = odd_tail = cur; else { odd_tail->next = cur; odd_tail = cur; }
        } else {
            if (!even_head) even_head = even_tail = cur; else { even_tail->next = cur; even_tail = cur; }
        }
        idx++;
        cur = nxt;
    }
    // Concatenate odd then even
    Node* new_head = odd_head ? odd_head : even_head;
    Node* new_tail = even_tail ? even_tail : odd_tail; // if even exists, its tail; else odd tail
    if (odd_tail) odd_tail->next = even_head;
    // Append to dst tail
    if (dst.empty()) {
        dst.head_ = new_head;
        dst.tail_ = new_tail;
    } else {
        if (new_head) {
            dst.tail_->next = new_head;
            dst.tail_ = new_tail;
        }
    }
    dst.size_ += src.size_;
    src.head_ = src.tail_ = nullptr;
    src.size_ = 0;
}
    
// ======================================================




// ================== Game State Structure Implementation ===================
// If you added functions to the GameState structure, you can implement them here





// ======================================================




// ================= Card Class Implementation ===========================

// === Score Card Class Implementation ===
class ScoreCard; // fwd already
ScoreCard::ScoreCard(int point) : point_(point) {}

void ScoreCard::play(GameState &game_state) {
   long long gained = (static_cast<long long>(point_) + game_state.power_plus) * game_state.multiplier;
   game_state.total_score += gained;
   // reset multiplier after scoring
   game_state.multiplier = 1;
}
// ===================

// === Skill Card Class Implementation ===
SkillCard::SkillCard(SkillCardType skill_card_type) {
    // TODO: Implement this constructor
}
SkillCard::SkillCard(SkillCardType skill_card_type) : type_(skill_card_type) {}
void SkillCard::play(GameState &game_state) {
    if (type_ == SkillCardType::MULTIPLIER) {
        game_state.multiplier += 1;
    } else if (type_ == SkillCardType::HEAD_BUTT) {
        // Move discard tail to draw head, if any
        Node* tail = game_state.discard_pile_.popTailNode();
        if (tail) {
            game_state.draw_pile_.pushHeadNode(tail);
        }
    }
}
// ===================

// === Power Card Class Implementation ===

// === Power Card Class Implementation ===
PowerCard::PowerCard(int plus_count) : plus_count_(plus_count) {}
void PowerCard::play(GameState &game_state) {
    game_state.power_plus += plus_count_;
}
// ===================

// ======================================================




// ================= Pile Class Implementation ===========================
Pile::Pile() : size_(0), head_(nullptr), tail_(nullptr) {}
Pile::~Pile() {
    // delete all remaining cards and nodes
    Node* cur = head_;
    while (cur) {
        Node* nxt = cur->next;
        delete cur->card;
        delete cur;
        cur = nxt;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}

/**
  * Add a card to the end of the pile
  * TODO: Implement this function
  */
void Pile::appendCard(Card* card) {
    if (!card) return;
    Node* node = new Node(card);
    if (!head_) {
        head_ = tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    size_++;
}

Card* Pile::popHead() {
    if (!head_) return nullptr;
    Node* node = head_;
    head_ = head_->next;
    if (!head_) tail_ = nullptr;
    node->next = nullptr;
    Card* c = node->card;
    delete node;
    size_--;
    return c;
}

void Pile::appendNode(Node* node) {
    if (!node) return;
    node->next = nullptr;
    if (!head_) head_ = tail_ = node; else { tail_->next = node; tail_ = node; }
    size_++;
}

Node* Pile::popTailNode() {
    if (!tail_) return nullptr;
    Node* ret = tail_;
    if (head_ == tail_) {
        head_ = tail_ = nullptr;
    } else {
        // find prev
        Node* cur = head_;
        while (cur->next != tail_) cur = cur->next;
        cur->next = nullptr;
        tail_ = cur;
    }
    size_--;
    ret->next = nullptr;
    return ret;
}

Node* Pile::appendNew(Card* card) {
    if (!card) return nullptr;
    Node* n = new Node(card);
    if (!head_) head_ = tail_ = n; else { tail_->next = n; tail_ = n; }
    size_++;
    return n;
}

void Pile::pushHeadNode(Node* node) {
    if (!node) return;
    node->next = head_;
    head_ = node;
    if (!tail_) tail_ = node;
    size_++;
}

// TODO: Implement the functions you declared

// ======================================================




// ================= Game Controller Class Implementation ======================

/**
 * Constructor, initialize game state and shuffle mode
 * @param mode Shuffle mode, 1 for outShuffle, 2 for inShuffle, 3 for oddEvenShuffle
 * TODO: Implement this function
 */
GameController::GameController(int mode){
    if (mode == 1) shuffle_ = &outShuffle;
    else if (mode == 2) shuffle_ = &inShuffle;
    else if (mode == 3) shuffle_ = &oddEvenShuffle;
    else throw std::runtime_error("Invalid Operation");
}
/**
 * Draw 5 cards from the draw pile to the hand pile
 * TODO: Implement this function
 */
void GameController::draw() {
    int to_draw = 5;
    while (to_draw > 0) {
        if (game_state_.draw_pile_.empty()) {
            // Only shuffle during draw if discard not empty
            if (!game_state_.discard_pile_.empty()) {
                shuffle();
            } else {
                break;
            }
        }
        Card* c = game_state_.draw_pile_.popHead();
        if (!c) break;
        game_state_.hand_.appendCard(c);
        to_draw--;
    }
}

/**
 * Play the card_to_play-th card in the hand pile (counting from 1)
 * TODO: Implement this function
 * Reference implementation approach:
    * 1. Find the corresponding hand card node
    * 2. Remove the card from the hand pile
    * 3. Execute the card's effect
    * 4. If it's a score card or skill card, move it to the discard pile; if it's a power card, delete it
 */
void GameController::play(int card_to_play) {
    if (card_to_play <= 0 || card_to_play > game_state_.hand_.size_) {
        throw std::runtime_error("Invalid Operation");
    }
    // Find node
    Node* prev = nullptr;
    Node* cur = game_state_.hand_.head_;
    int idx = 1;
    while (idx < card_to_play) { prev = cur; cur = cur->next; idx++; }
    // detach cur from hand
    if (prev) prev->next = cur->next; else game_state_.hand_.head_ = cur->next;
    if (cur == game_state_.hand_.tail_) game_state_.hand_.tail_ = prev;
    game_state_.hand_.size_--;
    cur->next = nullptr;
    Card* card = cur->card;
    delete cur; // node removed
    // Detect dynamic type via virtual dispatch: we can try dynamic_cast
    // Execute effect first
    card->play(game_state_);
    // Determine where card goes
    if (dynamic_cast<PowerCard*>(card) != nullptr) {
        delete card; // destroyed
    } else {
        // move to discard tail
        game_state_.discard_pile_.appendCard(card);
    }
}

/**
 * Shuffle in the specified manner
 * TODO: Implement this function
 */
void GameController::shuffle() {
    if (shuffle_) shuffle_(game_state_);
}

/**
 * End the current turn, move all cards in the hand pile to the discard pile
 * TODO: Implement this function
 */
void GameController::finish() {
    // Move all cards from hand to discard preserving order
    while (!game_state_.hand_.empty()) {
        Card* c = game_state_.hand_.popHead();
        game_state_.discard_pile_.appendCard(c);
    }
}

/**
 * Query current total score
 * TODO: Implement this function
 */
int GameController::queryScore() {
    return static_cast<int>(game_state_.total_score);
}

#endif //GAME_H
