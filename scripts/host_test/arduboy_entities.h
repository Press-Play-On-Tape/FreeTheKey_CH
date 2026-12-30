// The Arduboy game's classes, from original/src, without its hardware headers.
namespace Constants { constexpr uint8_t Level_Count = 40, Block_Count = 25, Undo_Count = 30, NoBlock = Block_Count - 1; }


struct Base {

    private:

        uint8_t xy = 0;
        uint8_t prevXY[Constants::Undo_Count];

    public:

        uint8_t getX() const                            { return (this->xy >> 4) & 0x0F; }
        uint8_t getY() const                            { return this->xy & 0x0F; }

        void setX(uint8_t x)                            { this->xy = ((x & 0x0F) << 4) | (this->xy & 0x0F); }
        void setY(uint8_t y)                            { this->xy = (xy & 0xF0) | (y & 0x0F); }

        void incX()                                     { this->setX((this->getX() + 1) & 0x0F); }
        void decX()                                     { this->setX((this->getX() - 1) & 0x0F); }
        void incY()                                     { this->setY((this->getY() + 1) & 0x0F); }
        void decY()                                     { this->setY((this->getY() - 1) & 0x0F); }
        
        void reset() {

            this->xy = 0;

            for (uint8_t i = 0; i < Constants::Undo_Count; i++) {
                this->prevXY[i] = 0;            
            }

        }

        void captureMove() {

            for (uint8_t i = 0; i < Constants::Undo_Count - 1; i++) {
                this->prevXY[i] = this->prevXY[i + 1];            
            }    

            this->prevXY[Constants::Undo_Count - 1] = this->xy;            

        }

        void revertMove() {

            this->xy = this->prevXY[Constants::Undo_Count - 1];            
     
            for (uint8_t i = Constants::Undo_Count - 1; i > 0; i--) {
                this->prevXY[i] = this->prevXY[i - 1];            
            }    

            this->prevXY[0] = 0;            
   
        }

};


struct Player : public Base {

    private:

    public:

};


struct Block : public Base {

    private:

        BlockType blockType = BlockType::None;

    public:

        BlockType getBlockType()                        { return this->blockType; }

        void setBlockType(BlockType val)                { this->blockType = val; }

        void reset() {
        
            this->setX(0);
            this->setY(0);
            this->blockType = BlockType::None;
            Base::reset();

        }

};


struct Puzzle {

    private:

        PuzzleStatus status = PuzzleStatus::Locked;
        uint16_t numberOfMoves;

    public:

        uint16_t getNumberOfMoves() const               { return this->numberOfMoves; }
        PuzzleStatus getStatus() const                  { return this->status; }

        void setNumberOfMoves(uint16_t val)             { this->numberOfMoves = val; }
        void setStatus(PuzzleStatus val)                { this->status = val; }

};


struct Game {

    private:

        Player player;
        Puzzle puzzles[Constants::Level_Count];
        Block blocks[Constants::Block_Count];
        uint16_t frameCount = 0;
        uint16_t moveCount = 0;
        uint8_t undoCount = 0;
        uint8_t level = 0;

    public:

        uint8_t getLevel()                              { return this->level; }
        Puzzle &getPuzzle(uint8_t level)                { return this->puzzles[level]; }
        uint8_t getUndoCount()                          { return this->undoCount; }
        uint16_t getMoveCount()                         { return this->moveCount; }
        uint16_t getFrameCount()                        { return this->frameCount; }
        uint16_t getFrameCount(uint8_t half)            { return (this->frameCount % half) < (half / 2); }
        Player &getPlayer()                             { return this->player; }
        Block &getBlock(uint8_t idx)                    { return this->blocks[idx]; }

        void setLevel(uint8_t val)                      { this->level = val; }
        void setFrameCount(uint16_t val)                { this->frameCount = val; }

        void reset() {
        
            this->player.reset();
            this->undoCount = 0;
            this->moveCount = 0;

            for (uint8_t i = 0; i < Constants::Block_Count; i++) {
            
                Block &block = this->blocks[i];
                block.reset();

            }
            
        }

        void captureMove() {

            this->player.captureMove();

            for (uint8_t i = 0; i < Constants::Block_Count; i++) {
            
                Block &block = this->blocks[i];
                block.captureMove();

            }

            this->moveCount++;
            if (this->undoCount < Constants::Undo_Count) this->undoCount++;

        }

        void revertMove() {

            if (this->undoCount == 0) return;

            this->moveCount--;
            this->player.revertMove();

            for (uint8_t i = 0; i < Constants::Block_Count; i++) {
            
                Block &block = this->blocks[i];
                block.revertMove();

            }

            this->undoCount--;

        }

        void incFrameCount() {

            this->frameCount++;

        }

        void resetFrameCount() {

            this->frameCount = 0;
            
        }

        void setBlock(uint8_t idx, uint8_t x, uint8_t y, BlockType blockType) {
        
            Block &block = this->blocks[idx];
            block.setX(x);
            block.setY(y);
            block.setBlockType(blockType);
            
        }


        uint8_t getBlock_Idx(uint8_t x, uint8_t y) {
        
            for (uint8_t i = 0; i < Constants::Block_Count; i++) {
            
                Block &block = this->blocks[i];

                switch ( block.getBlockType()) {
                
                    case BlockType::None:
                        return Constants::NoBlock;

                    case BlockType::Block_12:

                        if (block.getX() == x && (block.getY() == y || block.getY() + 1 == y)) {
                            return i;
                        }
                        
                        break;

                    case BlockType::Block_13:

                        if (block.getX() == x && (block.getY() == y || block.getY() + 1 == y || block.getY() + 2 == y)) {
                            return i;
                        }

                        break;

                    case BlockType::Block_21:
                    case BlockType::Key:

                        if ((block.getX() == x || block.getX() + 1 == x) && block.getY() == y) {
                            return i;
                        }
                        
                        break;                        

                    case BlockType::Block_31:

                        if ((block.getX() == x || block.getX() + 1 == x || block.getX() + 2 == x) && block.getY() == y) {
                            return i;
                        }
                        
                        break;                        
                
                }

            }

            return Constants::NoBlock;

        }

};
