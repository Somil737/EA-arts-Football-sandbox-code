#ifndef SAMBA_SANDBOX_H
#define SAMBA_SANDBOX_H

#include <vector>
#include <string>
#include <map>

// Forward declarations
class Participant;
class SandboxPlayer;
class SmallBall;
class TacticalObjective;

/**
 * Handles the physics and boundaries of the reduced-size training pitch.
 */
class BoxPitch {
private:
    float length;
    float width;
    struct Vector3 { float x, y, z; } boundsMin, boundsMax;

public:
    BoxPitch(float l, float w);
    bool isOutOfBounds(Vector3 position); // Check if ball/player left the box
    float getSurfaceFriction();          // Specialized friction for "Closed Game"
};

/**
 * Abstract base class for any entity on the pitch.
 */
class Participant {
protected:
    std::string name;
    float posX, posY, posZ;

public:
    virtual ~Participant() {}
    virtual void moveTo(float x, float y, float z) = 0;
    void requestPass();
};

/**
 * Specific implementation for players in the Sandbox.
 * Tracks "Ginga" and "Composure" as core metrics.
 */
class SandboxPlayer : public Participant {
private:
    int gingaRating;    // Unique flair stat
    int tightControl;   // Ability to keep ball in small spaces
    int composure;      // Resistance to pressure
    float fatigue;

public:
    // Gameplay Actions
    void performSkillMove(std::string moveType);
    bool interceptBall();
    void receivePass();
    void passBall(SandboxPlayer* target);

    // Getters/Setters
    int getGingaRating() const { return gingaRating; }
    void setGingaRating(int value) { gingaRating = value; }
};

/**
 * Specialized ball with lower bounce and higher drag.
 */
class SmallBall {
private:
    float frictionValue;
    float bounciness;
    struct Velocity { float vx, vy, vz; } currentVelocity;

public:
    void updatePhysics(float deltaTime);
    void onCollision(void* collider);
    void resetPos();
};

/**
 * Logic for specific drill goals (e.g., "Pass under pressure").
 */
class TacticalObjective {
private:
    std::string description;
    int targetCount;
    int currentCount;
    bool isAchieved;

public:
    void evaluateProgress();
    int getBonusXP();
};

/**
 * Tracks the real-time state of the mini-game.
 */
class BoxMatchState {
public:
    int scoreHome;
    int scoreAway;
    float matchTimer;
    enum MatchPhase { PRE_GAME, ACTIVE, PAUSED, FINISHED } currentPhase;

    void updateScore(int teamId);
    float getTimeRemaining();
    void resetMatchState();
};

/**
 * Main Controller class that manages the session and rewards.
 */
class SambaSession {
private:
    long startTime;
    int duration;
    std::vector<Participant*> participants;
    BoxPitch* pitch;
    SmallBall* ball;
    TacticalObjective* currentObjective;
    BoxMatchState* state;

public:
    SambaSession();
    ~SambaSession();

    void start();
    void checkRules();
    void calculateRewards(); // Interface with the main career save
    void endSession();
};

/**
 * Evaluates recruits during the "Samba Showcase" module.
 */
class ScoutEvaluator {
private:
    float scoutRating;
    std::vector<std::string> scoutNotes;

public:
    void observePerformance(SandboxPlayer* recruit);
    void generatePotentialReport();
    char assignRecruitGrade(); // A-F grading
};

/**
 * Bridges the Sandbox results to the main game's RPG stats.
 */
class DevelopmentTracker {
private:
    std::map<std::string, int> statIncrements;

public:
    void applyPermanentBoosts(SandboxPlayer* player);
    void calculateGingaGrowth();
    void finalizeStats();
};

#endif // SAMBA_SANDBOX_H