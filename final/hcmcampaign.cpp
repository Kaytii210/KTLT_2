#include "hcmcampaign.h"
//! Lớp Position
Position::Position(int r, int c) : r(r), c(c) {}
Position::Position(const string &str_pos) {
    char a;
    stringstream ss(str_pos);
    ss >> a >> r >> a >> c >> a;
}
string Position::str() const {
    return "(" + to_string(r) + "," + to_string(c) + ")";
}
//! Lớp Unit
Unit::Unit(int quantity, int weight, Position pos) : quantity(quantity), weight(weight), pos(pos), attackScore(1) {}
Unit::~Unit() {}
int Unit::getInfantryAttackScore() const {
    return (getType() * 56 + quantity * weight);
}
int Unit::stringToInt(const string &str) {
    if (str == "SNIPER" || str == "TRUCK") return 0;
    else if (str == "ANTIAIRCRAFTSQUAD" || str == "MORTAR") return 1;
    else if (str == "MORTARSQUAD" || str == "ANTIAIRCRAFT") return 2;
    else if (str == "ENGINEER" || str == "ARMOREDCAR") return 3;
    else if (str == "SPECIALFORCES" || str == "APC") return 4;
    else if (str == "REGULARINFANTRY" || str == "ARTILLERY") return 5;
    else if ( str == "TANK") return 6;
    return -1;
}
//! Lớp Infantry
bool Infantry::isPerfectSquare(int n) {
    int x = sqrt(n);
    return x * x == n;
}
int Infantry::personalnum(int num) {
    num += 1975;
    while (num >= 10) {
        int sum = 0;
        while (num > 0) {
            sum += num % 10;
            num /= 10;
        }
        num = sum;
    }
    return num;
}
string Infantry::InfantryToString(InfantryType infantryType) {
    switch (infantryType) {
    case SNIPER: return "SNIPER";
    case ANTIAIRCRAFTSQUAD: return "ANTIAIRCRAFTSQUAD";
    case MORTARSQUAD: return "MORTARSQUAD";
    case ENGINEER: return "ENGINEER";
    case SPECIALFORCES: return "SPECIALFORCES";
    case REGULARINFANTRY: return "REGULARINFANTRY";
    default: return "";
    }
}
Infantry::Infantry(int quantity, int weight, const Position pos, InfantryType infantryType)
    : Unit(quantity, weight, pos), infantryType(infantryType) {}
int Infantry::getAttackScore() {
    double score = infantryType * 56 + quantity * weight;
    if (infantryType == SPECIALFORCES && isPerfectSquare(weight)) {
        score += 75;
    }
    if (personalnum(score) > 7) {
        quantity = ceil(quantity + quantity * 20.0 / 100);
        score = infantryType * 56 + quantity * weight;
    }
    else if (personalnum(score) < 3) {
        quantity = ceil(quantity - quantity * 10.0 / 100);
    }
    score = infantryType * 56 + quantity * weight;
    return ceil(score * attackScore);
}
string Infantry::str() const {
    stringstream ss;
    ss << "Infantry[infantryType=" << InfantryToString(infantryType)
       << ",quantity=" << quantity
       << ",weight=" << weight
       << ",position=" << pos.str() << "]";
    return ss.str();
}
//! Lớp Vehicle
Vehicle::Vehicle(int quantity, int weight, const Position pos, VehicleType vehicleType)
    : Unit(quantity, weight, pos), vehicleType(vehicleType) {}
int Vehicle::getAttackScore() {
    double score = ((vehicleType * 304 + quantity * weight) / 30.0);
    return ceil(score * attackScore);
}
string Vehicle::VehicleToString(VehicleType vehicleType) {
    switch (vehicleType) {
    case TRUCK: return "TRUCK";
    case MORTAR: return "MORTAR";
    case ANTIAIRCRAFT: return "ANTIAIRCRAFT";
    case ARMOREDCAR: return "ARMOREDCAR";
    case APC: return "APC";
    case ARTILLERY: return "ARTILLERY";
    case TANK: return "TANK";
    default: return "";
    }
}
string Vehicle::str() const {
    stringstream ss;
    ss << "Vehicle[vehicleType=" << VehicleToString(vehicleType)
       << ",quantity=" << quantity
       << ",weight=" << weight
       << ",position=" << pos.str() << "]";
    return ss.str();
}
//! Lớp UnitList
void UnitList::insertFirst(Node *&head, Unit *u) {
    Node *tmp = new Node(u);
    tmp->next = head;
    head = tmp;
}
void UnitList::insertLast(Node *&head, Unit *u) {
    Node *tmp = new Node(u);
    if (head == nullptr) {
        head = tmp;
    }
    else {
        Node *p = head;
        while (p->next != nullptr) {
            p = p->next;
        }
        p->next = tmp;
    }
}
int UnitList::size(Node *temp) const {
    int count = 0;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}
bool UnitList::isSpecial(int n) {
    if (n == 0 || n == 1)
        return true;
    int pbase[] = {3, 5, 7};
    for (int base : pbase) {
        int temp = n;
        for (int i = log(n) / log(base); i >= 0; i--) {
            if (temp >= pow(base, i)) {
                temp -= pow(base, i);
            }
        }
        if (temp == 0) return true;
    }
    return false;
}
UnitList::UnitList(int capacity) : countInfantry(0), countVehicle(0), capacity(capacity), head(nullptr) {
}
UnitList::~UnitList() {
    Node* current = head;
    while (current) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}
bool UnitList::insert(Unit *unit) {
    if (unit == nullptr) return false;
    if (unit->isVehicle() && isContain(static_cast<VehicleType>(unit->getType()))) {
        Node *temp = head;
        while (temp) {
            if (temp->unit->isVehicle() && temp->unit->getType() == unit->getType()) {
                temp->unit->setQuantity(temp->unit->getQuantity() + unit->getQuantity());
                if (unit->getWeight() > temp->unit->getWeight()) {
                    temp->unit->setWeight(unit->getWeight());
                }
                return false;
            }
            temp = temp->next;
        }
    } 
    else if (unit->isInfantry() && isContain(static_cast<InfantryType>(unit->getType()))) {
        Node *temp = head;
        while (temp) {
            if (temp->unit->isInfantry() && temp->unit->getType() == unit->getType()) {
                temp->unit->setQuantity(temp->unit->getQuantity() + unit->getQuantity());
                if (unit->getWeight() > temp->unit->getWeight()) {
                    temp->unit->setWeight(unit->getWeight());
                }
                temp->unit->getAttackScore();
                return false;
            }
            temp = temp->next;
        }
    } 
    else {
        if (size(head) >= capacity) return false;
        if (unit->isVehicle()) {
            insertLast(head, unit);
            countVehicle++;
        } else {
            insertFirst(head, unit);
            countInfantry++;
        }
        return true;
    }
    return false;
}
bool UnitList::isContain(VehicleType vehicleType)
{
    Node *temp = head;
    while (temp != nullptr) {
        if (temp->unit->isVehicle() && temp->unit->getType() == vehicleType) return true;
        temp = temp->next;
    }
    return false;
}
bool UnitList::isContain(InfantryType infantryType) {
    Node *temp = head;
    while (temp != nullptr) {
        if (temp->unit->isInfantry() && temp->unit->getType() == infantryType) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}
vector<Unit *> UnitList::getUnits() const {
    vector<Unit *> result;
    Node *temp = head;
    while (temp != nullptr) {
        result.push_back(temp->unit);
        temp = temp->next;
    }
    return result;
}
string UnitList::str() const {
    Node *temp = head;
    stringstream ss, ss1;
    int countVehicle = 0, countInfantry = 0;
    while (temp != nullptr) {
        if (temp->unit->isVehicle()) { countVehicle++; }
        else { countInfantry++; }
        ss1 << temp->unit->str();
        if (temp->next != nullptr) { ss1 << ","; }
        temp = temp->next;
    }
    ss << "UnitList[count_vehicle=" << to_string(countVehicle)
       << ";count_infantry=" << to_string(countInfantry);
    if (ss1.str() != "") {
        ss << ";" << ss1.str() << "]";
    }
    else {
        ss << "]";
    }
    return ss.str();
}
void UnitList::remove(Unit *unit) {
    Node *temp = head, *prev = nullptr;
    while (temp != nullptr) {
        Node *next = temp->next;
        if (temp->unit == unit) {
            if (prev == nullptr) {
                head = temp->next;
            }
            else {
                prev->next = temp->next;
            }
            delete temp;
            break;
        }
        prev = temp;
        temp = next;
    }
}
//! Lớp Army
void Army::removeLowAttackScore() {
    UnitList::Node *temp = unitList->getHead();
    while (temp != nullptr) {
        UnitList::Node *next = temp->next;
        if (temp->unit->isInfantry() && temp->unit->getInfantryAttackScore() <= 5) {
            unitList->remove(temp->unit);
        }
        else if (temp->unit->getAttackScore() <= 5) {
            unitList->remove(temp->unit);
        }
        temp = next;
    }
    this->updateScore();
}
int Army::checkLF(double LF) {
    LF = ceil(LF);
    if (LF < 0) return 0;
    else if (LF > 1000) return 1000;
    return LF;
}
int Army::checkEXP(double EXP) {
    EXP = ceil(EXP);
    if (EXP < 0) return 0;
    else if (EXP > 500) return 500;
    else return EXP;
}
Army::Army(Unit **unitArray, int size, string name, BattleField *battleField) : name(name), battleField(battleField) {
    LF = 0, EXP = 0;
    for (int i = 0; i < size; ++i) {
        if (unitArray[i]->isVehicle()) {
            LF += unitArray[i]->getAttackScore();
        }
        else if (unitArray[i]->isInfantry()) {
            EXP += unitArray[i]->getAttackScore();
        }
    }
    this->LF = checkLF(LF);
    this->EXP = checkEXP(EXP);
    this->unitList = new UnitList(UnitList::isSpecial(LF + EXP) ? 12 : 8);
    for (int i = 0; i < size; ++i) {
        if (unitArray[i] != nullptr) {
            unitList->insert(unitArray[i]);
        }
    }
}
Army::~Army() {
    delete unitList;
}
string Army::str() const {
    return "Army[name=" + name + ",LF=" + to_string(LF) + ",EXP=" + to_string(EXP) + "]";
}
void Army::updateScore() {
    UnitList::Node *temp = unitList->getHead();
    double newLF = 0, newEXP = 0;
    while (temp != nullptr) {
        temp->unit->setAttackScore(1);
        if (temp->unit->isVehicle()) {
            newLF += temp->unit->getAttackScore();
        }
        else if (temp->unit->isInfantry()) {
            newEXP += temp->unit->getAttackScore();
        }
        temp = temp->next;
    }
    this->LF = checkLF(newLF);
    this->EXP = checkEXP(newEXP);
}
vector<Unit *> Army::knapsack(vector<Unit *> units, int enemyScore) {
    vector<Unit *> bestCombination;
    int bestScore = INT_MAX;
    int n = units.size();
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<Unit *> currentCombination;
        int currentScore = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                currentCombination.push_back(units[i]);
                if(units[i]->isVehicle()) currentScore += units[i]->getAttackScore();
                else currentScore += units[i]->getInfantryAttackScore();
            }
        }
        if (currentScore > enemyScore && currentScore < bestScore) {
            bestScore = currentScore;
            bestCombination = currentCombination;
        }
    }
    return bestCombination;
}
//! CLASS LiberationArmy
LiberationArmy::LiberationArmy(Unit **unitArray, int size, string name, BattleField *battleField)
    : Army(unitArray, size, name, battleField) {}
LiberationArmy::~LiberationArmy() {}
void LiberationArmy::fight(Army *enemy, bool defense) {
    double enemyLF = enemy->getLF(), enemyEXP = enemy->getEXP(), newLF = this->LF, newEXP = this->EXP;
    if (!defense) {
        newLF = checkLF(LF * 1.5);
        newEXP = checkEXP(EXP * 1.5);
        vector<Unit *> InfantryUnits, VehicleUnits;
        UnitList::Node *temp = this->unitList->getHead();
        while (temp != nullptr) {
            if (temp->unit->isVehicle()) {
                VehicleUnits.push_back(temp->unit);
            }
            else if (temp->unit->isInfantry()) {
                InfantryUnits.push_back(temp->unit);
            }
            temp = temp->next;
        }
        vector<Unit *> comboA = knapsack(InfantryUnits, enemyEXP);
        vector<Unit *> comboB = knapsack(VehicleUnits, enemyLF);
        if (!comboA.empty() && !comboB.empty()) {
            for (Unit* u : comboA) {
                unitList->remove(u);
            }
            for (Unit* u : comboB) {
                unitList->remove(u);
            }
            removeEnemy(enemy);
            this->updateScore();
            enemy->updateScore();
        }
        else if (!comboA.empty() && comboB.empty() && newLF > enemyLF) {
            for (Unit* u : comboA) {
                    unitList->remove(u);
            }
            UnitList::Node *temp = unitList->getHead();
            while (temp != nullptr) {
                UnitList::Node* next = temp->next;
                if (temp->unit->isVehicle()) {
                    unitList->remove(temp->unit);
                }
                temp = next;
            }
            removeEnemy(enemy);
            this->updateScore();
            enemy->updateScore();
        }
        else if (!comboB.empty() && comboA.empty() && newEXP > enemyEXP) {
            for(Unit* u : comboB) {
                    unitList->remove(u);
            }
            UnitList::Node *temp = unitList->getHead();
            while (temp != nullptr) {
                UnitList::Node *next = temp->next;
                if (temp->unit->isInfantry()) {
                    unitList->remove(temp->unit);
                }
                temp = next;
            }
            removeEnemy(enemy);
            this->updateScore();
            enemy->updateScore();
        }
        else noBattle(defense);
    }
    else {
        newLF = checkLF(LF * 1.3);
        newEXP = checkEXP(EXP * 1.3);
        if (newLF > enemyLF && newEXP > enemyEXP) {
            LF = newLF;
            EXP = newEXP;
        }
        else if (newLF > enemyLF || newEXP > enemyEXP) {
            noBattle(defense);
        }
        else {
            while (newLF < enemyLF && newEXP < enemyEXP) {
                UnitList::Node *temp = unitList->getHead();
                while (temp) {
                    temp->unit->setQuantity(nextFibonacci(temp->unit->getQuantity()));
                    temp = temp->next;
                }
                this->updateScore();
                newLF = LF;
                newEXP = EXP;
            }
            if (newLF > enemyLF && newEXP > enemyEXP) {
            LF = newLF;
            EXP = newEXP;
            }
            else if (newLF > enemyLF || newEXP > enemyEXP) {
                noBattle(defense);
            }
        }
    }
}
string LiberationArmy::str() const {
    // TODO: Implement
    stringstream ss;
    ss << "LiberationArmy["
       << "LF=" << LF
       << ",EXP=" << EXP
       << ',' << "unitList=" << unitList->str()
       << ",battleField=";
    if (battleField != nullptr) {
        ss << battleField->str();
    }
    ss << "]";
    return ss.str();
}
int LiberationArmy::nextFibonacci(int value) {
    if (value < 0) { return 0; }
    int a = 0, b = 1;
    while (b <= value) {
        int temp = b;
        b = a + b;
        a = temp;
    }
    return b;
}
void LiberationArmy::removeEnemy(Army *enemy) {
    UnitList::Node *temp = unitList->getHead();
    vector<Unit *> enemyUnits = enemy->getUnitList()->getUnits();
    int left = 0, right = enemyUnits.size() - 1;
    while (left < right) {
        Unit *temp = enemyUnits[left];
        enemyUnits[left] = enemyUnits[right];
        enemyUnits[right] = temp;
        left++;
        right--;
    }
    for (auto unit : enemyUnits) {
        if (unitList->size(temp) >= unitList->getCapacity()) {
            break;
        }
        unitList->insert(unit);
        enemy->getUnitList()->remove(unit);
    }
}
void LiberationArmy::noBattle(bool defense) {
    UnitList::Node *temp = unitList->getHead();
    while (temp != nullptr) {
        if(!defense) {
            temp->unit->setWeight(ceil(temp->unit->getWeight() * 0.9));
        }
        else {
            temp->unit->setQuantity(ceil(temp->unit->getQuantity() * 0.9));
        }
        temp = temp->next;
    }
    this->updateScore();
}
//! CLASS ARVN
ARVN::ARVN(Unit **unitArray, int size, string name, BattleField *battleField)
    : Army(unitArray, size, name, battleField) {}
ARVN::~ARVN() {}
void ARVN::fight(Army *enemy, bool defense) {
    double enemyLF = enemy->getLF();
    double enemyEXP = enemy->getEXP();
    if (!defense) {
        UnitList::Node *temp = unitList->getHead();
        while (temp != nullptr) {
            temp->unit->setQuantity(ceil(temp->unit->getQuantity() * 0.8));
            temp = temp->next;
        }
        this->checkQuantity();
        this->updateScore();
    }
    else {
        double newLF = checkLF(LF * 1.5);
        double newEXP = checkEXP(EXP * 1.5);
        vector<Unit *> InfantryUnits, VehicleUnits;
        UnitList::Node *temp = enemy->getUnitList()->getHead();
        while (temp != nullptr) {
            if (temp->unit->isVehicle()) {
                VehicleUnits.push_back(temp->unit);
            }
            else if (temp->unit->isInfantry()) {
                InfantryUnits.push_back(temp->unit);
            }
            temp = temp->next;
        }
        vector<Unit *> comboA = knapsack(InfantryUnits, this->EXP);
        vector<Unit *> comboB = knapsack(VehicleUnits, this->LF);
        if ((!comboA.empty() && !comboB.empty()) || (!comboA.empty() && comboB.empty() && newLF < enemyLF) || (comboA.empty() && !comboB.empty() && newEXP < enemyEXP)) {
            UnitList::Node *temp = unitList->getHead();
            while (temp != nullptr) {
                temp->unit->setWeight(ceil(temp->unit->getWeight() * 0.8));
                temp = temp->next;
            }
            updateScore();
        }
        for (Unit* u : comboA) {
                unitList->remove(u);
        }
        for (Unit* u : comboB) {
            unitList->remove(u);
        }
    }
}
string ARVN::str() const {
    stringstream ss;
    ss << "ARVN["
       << "LF=" << LF
       << ",EXP=" << EXP
       << ",unitList=" << unitList->str()
       << ",battleField=";
    if (battleField != nullptr) {
        ss << battleField->str();
    }
    ss << "]";
    return ss.str();
}
void ARVN::checkQuantity() {
    UnitList::Node *temp = unitList->getHead();
    while (temp != nullptr) {
        UnitList::Node *next = temp->next;
        if (temp->unit->getQuantity() == 1) {
            unitList->remove(temp->unit);
        }
        temp = next;
    }
}
//! Lớp TerrainElement và các lớp con
TerrainElement::TerrainElement(Position pos) : pos(pos) {}
TerrainElement::~TerrainElement() {}
double TerrainElement::calculateDistance(const Position &pos1, const Position &pos2) {
    double rowDiff = pos1.getRow() - pos2.getRow(), colDiff = pos1.getCol() - pos2.getCol();
    return (sqrt(rowDiff * rowDiff + colDiff * colDiff));
}
void Mountain::getEffect(Army *army) {
    if (!army) return;
    UnitList::Node *head = army->getUnitList()->getHead();
    UnitList::Node *temp = head;
    double newLF = 0, newEXP = 0;
    double radius = army->isLiberationArmy() ? 2 : 4;
    double inEXP = army->isLiberationArmy() ? 0.3 : 0.2;
    double deLF = army->isLiberationArmy() ? 0.1 : 0.05;
    while (temp != nullptr) {
        double distance = calculateDistance(temp->unit->getCurrentPosition(), this->pos);
        if (temp->unit->isInfantry() && distance <= radius) {
            newEXP += ceil(temp->unit->getInfantryAttackScore() * inEXP);
        }
        else if (temp->unit->isVehicle() && distance <= radius) {
            newLF -= ceil(temp->unit->getAttackScore() * deLF);
        }
        temp = temp->next;
    }
    army->setEXP(army->checkEXP(newEXP + army->getEXP()));
    army->setLF(army->checkLF(newLF + army->getLF()));
}
void River::getEffect(Army *army) {
    if (!army) return;
    UnitList::Node *head = army->getUnitList()->getHead();
    UnitList::Node *temp = head;
    double radius = 2;
    double deEXP = 0.9;
    while (temp != nullptr) {
        double distance = calculateDistance(temp->unit->getCurrentPosition(), this->pos);
        if (temp->unit->isInfantry() && distance <= radius) {
            temp->unit->setAttackScore(deEXP*temp->unit->getScore());
        }
        temp = temp->next;
    }
}
void Urban::getEffect(Army *army) {
    if (!army) return;
    UnitList::Node *head = army->getUnitList()->getHead();
    UnitList::Node *temp = head;
    while (temp != nullptr) {
        double distance = calculateDistance(temp->unit->getCurrentPosition(), this->pos);
        if (distance == 0) { return; }
        double newInfantryAttackScore = 0, newVehicleAttackScore = 0;
        if (temp->unit->isInfantry()) {
            if (distance <= 5 && (temp->unit->getType() == 4 || temp->unit->getType() == 5)) {
                newInfantryAttackScore = 1 + ceil(((temp->unit->getInfantryAttackScore() * 2.0) / distance) / temp->unit->getInfantryAttackScore());
                temp->unit->setAttackScore(newInfantryAttackScore*temp->unit->getScore());
            }
            else if (distance <= 3 && temp->unit->getType() == 5) {
                newInfantryAttackScore = 1 + ceil(((temp->unit->getInfantryAttackScore() * 3.0) / (distance * 2.0)) / temp->unit->getInfantryAttackScore());
                temp->unit->setAttackScore(newInfantryAttackScore*temp->unit->getScore());
            }
        }
        else if (temp->unit->isVehicle() && distance <= 2 && temp->unit->getType() == 5) {
            temp->unit->setAttackScore(0.5*temp->unit->getScore());
        }
        temp = temp->next;
    }
}
void Fortification::getEffect(Army *army) {
    if (!army) return;
    UnitList::Node *head = army->getUnitList()->getHead();
    UnitList::Node *temp = head;
    double point = army->isLiberationArmy() ? 0.8 : 1.2;
    while (temp != nullptr) {
        double distance = calculateDistance(temp->unit->getCurrentPosition(), this->pos);
        if (army->isLiberationArmy() && distance <= 2) {
            if (temp->unit->isInfantry()) {
                temp->unit->setAttackScore(point*temp->unit->getScore());
            }
            else if (temp->unit->isVehicle()) {
                temp->unit->setAttackScore(point*temp->unit->getScore());
            }
        }
        else if (army->isARVN() && distance <= 2) {
            if (temp->unit->isInfantry()) {
                temp->unit->setAttackScore(point*temp->unit->getScore());
            }
            else if (temp->unit->isVehicle()) {
                temp->unit->setAttackScore(point*temp->unit->getScore());
            }
        }
        temp = temp->next;
    }
}
void SpecialZone::getEffect(Army *army) {
    if (!army) return;
    UnitList::Node *head = army->getUnitList()->getHead();
    UnitList::Node *temp = head;
    while (temp != nullptr) {
        double distance = calculateDistance(temp->unit->getCurrentPosition(), this->pos);
        if (temp->unit->isInfantry() && distance <= 1) {
            temp->unit->setAttackScore(0);
        }
        else if (temp->unit->isVehicle() && distance <= 1) {
            temp->unit->setAttackScore(0);
        }
        temp = temp->next;
    }
}
//! CLASS BattleField
BattleField::BattleField(int n_rows, int n_cols, const vector<Position *> &arrayForest,
                         const vector<Position *> &arrayRiver, const vector<Position *> &arrayFortification,
                         const vector<Position *> &arrayUrban, const vector<Position *> &arraySpecialZone)
    : n_rows(n_rows), n_cols(n_cols)
{
    terrain = new TerrainElement **[n_rows];
    for (int i = 0; i < n_rows; ++i) {
        terrain[i] = new TerrainElement *[n_cols];
        for (int j = 0; j < n_cols; ++j) {
            terrain[i][j] = new Road(Position(i, j));
        }
    }
    createTerrain(arrayForest, "Mountain");
    createTerrain(arrayRiver, "River");
    createTerrain(arrayFortification, "Fortification");
    createTerrain(arrayUrban, "Urban");
    createTerrain(arraySpecialZone, "SpecialZone");
}
BattleField::~BattleField() {
    for (int i = 0; i < n_rows; ++i) {
        for (int j = 0; j < n_cols; ++j) {
            delete terrain[i][j];
        }
        delete[] terrain[i];
    }
    delete[] terrain;
}
TerrainElement *BattleField::getElement(int r, int c) const {
    if (r < 0 || r >= n_rows || c < 0 || c >= n_cols) return nullptr;
    return terrain[r][c];
}
string BattleField::str() const {
    stringstream ss;
    ss << "BattleField[" << "n_rows=" << n_rows << ",n_cols=" << n_cols << "]";
    return ss.str();
}
void BattleField::createTerrain(const vector<Position *> &pos, const string &type) {
    for (Position *p : pos) {
        int r = p->getRow(), c = p->getCol();
        delete terrain[r][c];
        if (type == "Mountain") terrain[r][c] = new Mountain(*p);
        else if (type == "River") terrain[r][c] = new River(*p);
        else if (type == "Fortification") terrain[r][c] = new Fortification(*p);
        else if (type == "Urban") terrain[r][c] = new Urban(*p);
        else if (type == "SpecialZone") terrain[r][c] = new SpecialZone(*p);
    }
}
//! CLASS Configuration
string Configuration::removeSpace(const string &s) {
    string result;
    for (char c : s) {
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            result += c;
        }
    }
    return result;
}
size_t Configuration::findParen(const string &str, size_t start) {
    int count = 0;
    for (size_t i = start; i < str.size(); ++i) {
        if (str[i] == '(') { count++; }
        else if (str[i] == ')') {
            count--;
            if (count == 0) { return i; }
        }
    }
    return string::npos;
}
void Configuration::createPos(const string &line, vector<Position *> &array) {
    size_t start = line.find('[') + 1;
    size_t end = line.find(']');
    if (start == string::npos || end == string::npos || end <= start) return;
    string content = line.substr(start, end - start);
    if (content.empty()) return;
    stringstream ss(content);
    string pos;
    while (getline(ss, pos, ')')) {
        if (pos.empty()) continue;
        pos += ')';
        array.push_back(new Position(pos));
        ss.ignore(1);
    }
}
Configuration::Configuration(const string &filepath) {
    ifstream file(filepath);
    if (!file.is_open()) return;
    string line;
    while (getline(file, line)) {
        line = removeSpace(line);
        if (line.find("NUM_ROWS=") == 0) {
            string value = (line.length() > 9) ? line.substr(9) : "";
            if (value.empty()) { num_rows = -1; }
            else { num_rows = stoi(value); }
        }
        else if (line.find("NUM_COLS=") == 0) {
            string value = (line.length() > 9) ? line.substr(9) : "";
            if (value.empty()) { num_cols = -1; }
            else { num_cols = stoi(value); }
        }
        else if (line.find("ARRAY_FOREST=[") == 0) { createPos(line, arrayForest); }
        else if (line.find("ARRAY_RIVER=[") == 0) { createPos(line, arrayRiver); }
        else if (line.find("ARRAY_FORTIFICATION=[") == 0) { createPos(line, arrayFortification); }
        else if (line.find("ARRAY_URBAN=[") == 0) { createPos(line, arrayUrban); }
        else if (line.find("ARRAY_SPECIAL_ZONE=[") == 0) { createPos(line, arraySpecialZone); }
        else if (line.find("UNIT_LIST=[") == 0) {
            size_t start = line.find("[") + 1;
            size_t end = line.find("]");
            if (start == string::npos || end == string::npos || end <= start) continue;
            string unitlistData = line.substr(start, end - start);
            if (unitlistData.empty()) continue;
            size_t pos = 0;
            while (pos < unitlistData.length()) {
                size_t open = unitlistData.find('(', pos);
                size_t close = findParen(unitlistData, open);
                if (open == string::npos) { break;}
                if (close == string::npos) { break;}
                string unitType = unitlistData.substr(pos, open - pos);
                string unitData = unitlistData.substr(open + 1, close - open - 1);
                string a, b, c, d, e, position;
                int quantity, weight, armyType;
                stringstream ss(unitData);
                getline(ss, a, ',');
                getline(ss, b, ',');
                getline(ss, c, ',');
                getline(ss, d, ',');
                getline(ss, e);
                quantity = stoi(a);
                weight = stoi(b);
                armyType = stoi(e);
                position = c + "," + d;
                Unit *unit = nullptr;
                if (unitType == "TRUCK" || unitType == "MORTAR" || unitType == "ANTIAIRCRAFT" || unitType == "ARMOREDCAR" || unitType == "APC" || unitType == "ARTILLERY" || unitType == "TANK") {
                    unit = new Vehicle(quantity, weight, position, static_cast<VehicleType>(unit->stringToInt(unitType)));
                }
                else if (unitType == "SNIPER" || unitType == "ENGINEER" || unitType == "REGULARINFANTRY" || unitType == "MORTARSQUAD" || unitType == "ANTIAIRCRAFTSQUAD" || unitType == "SPECIALFORCES") {
                    unit = new Infantry(quantity, weight, position, static_cast<InfantryType>(unit->stringToInt(unitType)));
                }
                else unit = nullptr;
                if (unit != nullptr) {
                    if (armyType == 0)
                        liberationUnits.push_back(unit);
                    else
                        ARVNUnits.push_back(unit);
                }
                pos = close + 1;
                if (unitlistData[pos] == ',') pos++;
            }
        }
        else if (line.find("EVENT_CODE=") == 0) {
            string value = (line.length() > 11) ? line.substr(11) : "";
            int code = value.empty() ? -1 : stoi(value);
            if (code > 99) { eventCode = code % 100; }
            else if (code < 0) { eventCode = 0; }
            else { eventCode = code; }
        }
    }
    file.close();
}
Configuration::~Configuration() {
    for (Position *p : arrayForest)
        if(p) { delete p;}
    for (Position *p : arrayRiver)
        if(p) { delete p;}
    for (Position *p : arrayFortification)
        if(p) { delete p;}
    for (Position *p : arrayUrban)
        if(p) { delete p;}
    for (Position *p : arraySpecialZone)
        if(p) { delete p;}
    for (Unit *u : liberationUnits)
        if(u) { delete u;}
    for (Unit *u : ARVNUnits)
        if(u) { delete u;}
}
string Configuration::str() const {
    stringstream ss;
    ss << "[num_rows=" << (num_rows == -1 ? "" : to_string(num_rows))
       << ",num_cols=" << (num_cols == -1 ? "" : to_string(num_cols))
       << ",arrayForest=[" << (vectorToString(arrayForest).empty() ? "" : vectorToString(arrayForest))
       << "],arrayRiver=[" << (vectorToString(arrayRiver).empty() ? "" : vectorToString(arrayRiver))
       << "],arrayFortification=[" << (vectorToString(arrayFortification).empty() ? "" : vectorToString(arrayFortification))
       << "],arrayUrban=[" << (vectorToString(arrayUrban).empty() ? "" : vectorToString(arrayUrban))
       << "],arraySpecialZone=[" << (vectorToString(arraySpecialZone).empty() ? "" : vectorToString(arraySpecialZone))
       << "],liberationUnits=[" << (unitToString(liberationUnits).empty() ? "" : unitToString(liberationUnits))
       << "],ARVNUnits=[" << (unitToString(ARVNUnits).empty() ? "" : unitToString(ARVNUnits))
       << "],eventCode=" << eventCode << "]";
    return ss.str();
}
string Configuration::vectorToString(const vector<Position*>& vec) const {
    string result;
    for (const Position* item : vec) {
        result += item->str() + ",";
    }
    if (!result.empty()) result.pop_back();
    return result;
}

string Configuration::unitToString(const vector<Unit*>& vec) const {
    string result;
    for (const Unit* item : vec) {
        result += item->str() + ",";
    }
    if (!result.empty()) result.pop_back();
    return result;
}
//! Lớp HCMCampaign
HCMCampaign::HCMCampaign(const string &config_file_path) {
    config = new Configuration(config_file_path);
    battleField = new BattleField(
        config->getNumRows() + 1,
        config->getNumCols() + 1,
        config->getForestPositions(),
        config->getRiverPositions(),
        config->getFortificationPositions(),
        config->getUrbanPositions(),
        config->getSpecialZonePositions());
    const vector<Unit *> &libVec = config->getLiberationUnits();
    int libSize = libVec.size();
    Unit **libArray = new Unit *[libSize];
    for (int i = 0; i < libSize; ++i) {
        libArray[i] = libVec[i];
    }
    liberationArmy = new LiberationArmy(libArray, libSize, "LIBERATIONARMY", battleField);
    delete[] libArray;
    const vector<Unit *> &arvnVec = config->getARVNUnits();
    int arvnSize = arvnVec.size();
    Unit **arvnArray = new Unit *[arvnSize];
    for (int i = 0; i < arvnSize; ++i) {
        arvnArray[i] = arvnVec[i];
    }
    arvnArmy = new ARVN(arvnArray, arvnSize, "ARVN", battleField);
    delete[] arvnArray;
}
HCMCampaign::~HCMCampaign() {
    delete config;
    delete battleField;
    delete liberationArmy;
    delete arvnArmy;
}
void HCMCampaign::run() {
    if (!config || !battleField || !liberationArmy || !arvnArmy) { return;}
    vector<const vector<Position*>*> terrainPositions = {&config->getForestPositions(), &config->getRiverPositions(), &config->getFortificationPositions(), &config->getUrbanPositions(), &config->getSpecialZonePositions()};
    for (const auto& positions : terrainPositions) {
        for (Position* pos : *positions) {
            TerrainElement* terrain = battleField->getElement(pos->getRow(), pos->getCol());
            if (terrain) {
                terrain->getEffect(liberationArmy);
                terrain->getEffect(arvnArmy);
            }
        }
    }
    int eventCode = config->getEventCode();
    if (eventCode < 75) {
        liberationArmy->fight(arvnArmy, false);
        arvnArmy->fight(liberationArmy, true);
    }
    else {
        arvnArmy->fight(liberationArmy, false);
        liberationArmy->fight(arvnArmy, true);
        liberationArmy->fight(arvnArmy, false);
        arvnArmy->fight(liberationArmy, true);
    }
    liberationArmy->removeLowAttackScore();
    arvnArmy->removeLowAttackScore();
}
string HCMCampaign::printResult() {
    stringstream ss;
    ss << "LIBERATIONARMY[LF=" << liberationArmy->getLF() << ",EXP=" << liberationArmy->getEXP()
       << "]-ARVN[LF=" << arvnArmy->getLF() << ",EXP=" << arvnArmy->getEXP() << "]";
    return ss.str();
}