class ScoringSystem {
private:
    float accuracy = 0.0f;
    unsigned int totalKeyPresses = 0;
    unsigned int correctKeyPresses = 0;
public:
    ScoringSystem();

    void evaluate(unsigned int inputNote, unsigned int expectedNote);
    void reset();

    float getAccuracy();

    unsigned int rate();

    ~ScoringSystem();
};
