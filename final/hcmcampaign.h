// The library here is concretely set, students are not allowed to include any other libraries.
#ifndef _H_HCM_CAMPAIGN_H_
#define _H_HCM_CAMPAIGN_H_

#include "main.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
/// Complete the following functions
/// DO NOT modify any parameters in the functions.
////////////////////////////////////////////////////////////////////////

// Forward declaration
class Unit;
class UnitList;
class Army;
class TerrainElement;

class Vehicle;
class Infantry;

class LiberationArmy;
class ARVN;

class Position;

class Road;
class Mountain;
class River;
class Urban;
class Fortification;
class SpecialZone;

class BattleField;

class HCMCampaign;
class Configuration;

enum VehicleType
{
    TRUCK,
    MORTAR,
    ANTIAIRCRAFT,
    ARMOREDCAR,
    APC,
    ARTILLERY,
    TANK
};
enum InfantryType
{
    SNIPER,
    ANTIAIRCRAFTSQUAD,
    MORTARSQUAD,
    ENGINEER,
    SPECIALFORCES,
    REGULARINFANTRY
};
//! CLASS Position
class Position
{
private:
    int r, c;
public:
    Position(int r = 0, int c = 0);
    Position(const string &str_pos);
    int getRow() const { return r; }
    int getCol() const { return c; }
    void setRow(int newR) { this->r = newR; }
    void setCol(int newC) { this->c = newC; }
    string str() const;
};
//! CLASS Unit
class Unit
{
protected:
    int quantity, weight;
    Position pos;
    double attackScore;
public:
    Unit(int quantity, int weight, Position pos);
    virtual ~Unit();
    virtual int getAttackScore() = 0;
    int getInfantryAttackScore() const;
    virtual string str() const = 0;
    virtual int getQuantity() const { return this->quantity; }
    virtual int getWeight() const { return this->weight; }
    virtual int getType() const { return -1; }
    virtual string getPosition() const { return pos.str(); }
    virtual Position getCurrentPosition() const { return this->pos; };
    virtual void setQuantity(int newQuantity) = 0;
    virtual void setWeight(int newWeight) = 0;
    virtual void setPosition(Position newPos) = 0;
    void setAttackScore(double newScore) { this->attackScore = newScore; }
    double getScore() const { return this->attackScore; }
    virtual bool isInfantry() const { return false; }
    virtual bool isVehicle() const { return false; }
    int stringToInt(const string &str);
};
//! CLASS Infantry : public Unit
class Infantry : public Unit
{
private:
    InfantryType infantryType;
public:
    Infantry(int quantity, int weight, Position pos, InfantryType infantryType);
    ~Infantry() {}
    int getAttackScore() override;
    string str() const override;
    int getQuantity() const override { return this->quantity; }
    int getWeight() const override { return this->weight; }
    int getType() const override { return this->infantryType; }
    string getPosition() const { return pos.str(); }
    Position getCurrentPosition() const override { return this->pos; }
    void setQuantity(int newQuantity) override { this->quantity = (newQuantity > 0) ? newQuantity : 1; }
    void setWeight(int newWeight) override { this->weight = (newWeight > 0) ? newWeight : 1; }
    void setPosition(Position newPos) override { this->pos = newPos; }
    bool isInfantry() const override { return true; }
    bool isVehicle() const override { return false; }
    bool isPerfectSquare(int n);
    int personalnum(int num);
    static string InfantryToString(InfantryType infantryType);
};
//! CLASS Vehicle : public Unit
class Vehicle : public Unit
{
private:
    VehicleType vehicleType;
public:
    Vehicle(int quantity, int weight, Position pos, VehicleType vehicleType);
    ~Vehicle() {}
    int getAttackScore() override;
    string str() const override;
    int getWeight() const override { return this->weight; }
    int getQuantity() const override { return this->quantity; }
    int getType() const override { return this->vehicleType; }
    string getPosition() const { return pos.str(); }
    Position getCurrentPosition() const override { return this->pos; }
    void setQuantity(int newQuantity) override { this->quantity = (newQuantity > 0) ? newQuantity : 1; }
    void setWeight(int newWeight) override { this->weight = (newWeight > 0) ? newWeight : 1; }
    void setPosition(Position newPos) override { this->pos = newPos; }
    bool isVehicle() const override { return true; }
    bool isInfantry() const override { return false; }
    static string VehicleToString(VehicleType vehicleType);
};
//! CLASS UnitList
class UnitList
{
public:
    struct Node
    {
        Unit *unit;
        Node *next;
        Node(Unit *u) : unit(u), next(nullptr) {}
    };
    UnitList(int capacity);
    ~UnitList();
    bool insert(Unit *unit);
    bool isContain(VehicleType vehicleType);
    bool isContain(InfantryType infantryType);
    Node *getHead() const { return head; };
    int getCapacity() const { return capacity; }
    vector<Unit *> getUnits() const;
    int size(Node *a) const;
    void remove(Unit *unit);
    string str() const;
    static bool isSpecial(int n);
private:
    int capacity;
    int countVehicle, countInfantry;
    Node *head = nullptr;
    Node *makeNode(Unit *u);
    void insertFirst(Node *&head, Unit *unit);
    void insertLast(Node *&head, Unit *unit);
};
//! CLASS Army
class Army
{
protected:
    int LF;
    int EXP;
    string name;
    BattleField *battleField;
    UnitList *unitList;
public:
    Army(Unit **unitArray, int size, string name, BattleField *battleField);
    virtual ~Army();
    virtual void fight(Army *enemy, bool defense = false) = 0;
    virtual string str() const = 0;
    int getLF() const { return LF; }
    int getEXP() const { return EXP; }
    UnitList *getUnitList() const { return unitList; }
    void setLF(int newLF) { this->LF = checkLF(newLF); }
    void setEXP(int newEXP) { this->EXP = checkEXP(newEXP); }
    virtual bool isLiberationArmy() const { return false; }
    virtual bool isARVN() const { return false; }
    int checkLF(double LF);
    int checkEXP(double EXP);
    void updateScore();
    void removeLowAttackScore();
    vector<Unit *> knapsack(vector<Unit *> units, int enemyScore);
};
//! CLASS LiberationArmy
class LiberationArmy : public Army
{
private:
    int size_V = 0;
    int size_I = 0;
public:
    LiberationArmy(Unit **unitArray, int size, string name, BattleField *battleField);
    ~LiberationArmy();
    void fight(Army *enemy, bool defense) override;
    string str() const override;
    bool isLiberationArmy() const override { return true; }
    bool isARVN() const override { return false; }
    void removeUnit(UnitList *unitList, vector<Unit *> &Unit);
    void removeEnemy(Army *enemy);
    void noBattle(bool denfense);
    int nextFibonacci(int value);
};
//! CLASS ARVN
class ARVN : public Army
{
private:
public:
    ARVN(Unit **unitArray, int size, string name, BattleField *battleField);
    ~ARVN();
    void fight(Army *enemy, bool defense = false) override;
    string str() const override;
    void checkQuantity();
    bool isLiberationArmy() const override { return false; }
    bool isARVN() const override { return true; }
};
//! CLASS TerrainElement và các lớp dẫn xuất
class TerrainElement
{
protected:
    Position pos;
public:
    TerrainElement(Position);
    virtual ~TerrainElement();
    virtual void getEffect(Army *army) = 0;
    double calculateDistance(const Position &pos1, const Position &pos2);
};
class Road : public TerrainElement
{
public:
    Road(Position pos) : TerrainElement(pos) {}
    void getEffect(Army *army) { return;}
};
class Mountain : public TerrainElement
{
public:
    Mountain(Position pos) : TerrainElement(pos) {}
    void getEffect(Army *army);
};
class River : public TerrainElement
{
public:
    River(Position pos) : TerrainElement(pos) {}
    void getEffect(Army *army);
};
class Urban : public TerrainElement
{
public:
    Urban(Position pos) : TerrainElement(pos) {}
    void getEffect(Army *army);
};
class Fortification : public TerrainElement
{
public:
    Fortification(Position pos) : TerrainElement(pos) {}
    void getEffect(Army *army);
};
class SpecialZone : public TerrainElement
{
public:
    SpecialZone(Position pos) : TerrainElement(pos) {}
    void getEffect(Army *army);
};
//! CLASS BattleField
class BattleField
{
private:
    int n_rows, n_cols;
    TerrainElement ***terrain;

public:
    BattleField(int n_rows, int n_cols, const vector<Position *> &arrayForest,
                const vector<Position *> &arrayRiver, const vector<Position *> &arrayFortification,
                const vector<Position *> &arrayUrban, const vector<Position *> &arraySpecialZone);
    ~BattleField();
    TerrainElement *getElement(int r, int c) const;
    string str() const;
    void createTerrain(const vector<Position *> &pos, const string &type);
};
//! CLASS Configuration
class Configuration
{
private:
    int num_rows;
    int num_cols;
    vector<Position *> arrayForest;
    vector<Position *> arrayRiver;
    vector<Position *> arrayFortification;
    vector<Position *> arrayUrban;
    vector<Position *> arraySpecialZone;
    vector<Unit *> liberationUnits;
    vector<Unit *> ARVNUnits;
    int eventCode;
public:
    Configuration(const string &filepath);
    ~Configuration();
    string str() const;
    int getNumRows() const { return num_rows; }
    int getNumCols() const { return num_cols; }
    const vector<Position *> &getForestPositions() const { return arrayForest; }
    const vector<Position *> &getRiverPositions() const { return arrayRiver; }
    const vector<Position *> &getFortificationPositions() const { return arrayFortification; }
    const vector<Position *> &getUrbanPositions() const { return arrayUrban; }
    const vector<Position *> &getSpecialZonePositions() const { return arraySpecialZone; }
    int getEventCode() const { return eventCode; }
    vector<Unit *> &getLiberationUnits() { return liberationUnits; }
    vector<Unit *> &getARVNUnits() { return ARVNUnits; }
    string removeSpace(const string &s);
    size_t findParen(const string &str, size_t start);
    string vectorToString(const vector<Position *> &Position) const;
    string unitToString(const vector<Unit *> &Unit) const;
    void createPos(const string &line, vector<Position *> &array);
};
//! Lớp HCMCampaign
class HCMCampaign
{
private:
    Configuration *config;
    BattleField *battleField;
    LiberationArmy *liberationArmy;
    ARVN *arvnArmy;
public:
    HCMCampaign(const string &config_file_path);
    ~HCMCampaign();
    void run();
    string printResult();
};
#endif