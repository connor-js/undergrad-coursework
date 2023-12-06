// CMSC 341 - Fall 2023 - Project 4
#include "dealer.h"

// Name: CarDB (overloaded constructor)
// Desc: Sucesfully initiallises carDB with variables specified and
//       rest as defauly
// Preconditions: Size is a prime and hash + probe are valid
// Postconditions: Object is sucesfully initiallised
CarDB::CarDB(int size, hash_fn hash, prob_t probing = DEFPOLCY){
    // Makes sure number is prime and not above/below nums specified
    if (not isPrime(size)){size = findNextPrime(size);}
    if (size > MAXPRIME){size = MAXPRIME;}
    if (size < MINPRIME){size = MINPRIME;}

    // Assigns variables with confirmed proper size
    m_currentTable = new Car[size];
    m_currentCap = size;

    // Fills array with empty cars
    for (int i = 0; i < m_currentCap; i++){
        m_currentTable[i] = EMPTY;
    }

    // Assigns hash function and probing type
    m_hash = hash;
    m_currProbing = probing;

    // Sets the rest not specified to default
    m_currentSize = 0;
    m_currNumDeleted = 0;
    m_newPolicy = probing;
    m_oldTable = nullptr;
    m_oldCap = 0;
    m_oldSize = 0;
    m_oldNumDeleted = 0;
    m_oldProbing = probing;
}

// Name: changeProbPolicy
// Desc: Assigns new prob policy to be used during
//       next rehash
// Preconditions: Valid prob polict is input
// Postconditions: Change new policy to that input
CarDB::~CarDB(){
    // Deletes tables
    delete[] m_currentTable;
    delete[] m_oldTable;

    // Sets them to nullptr
    m_currentTable = nullptr;
    m_oldTable = nullptr;
}

// Name: changeProbPolicy
// Desc: Assigns new prob policy to be used during
//       next rehash
// Preconditions: Valid prob polict is input
// Postconditions: Change new policy to that input
void CarDB::changeProbPolicy(prob_t policy){
    m_newPolicy = policy;
}

// Name: insert
// Desc: Inserts a car into current table
// Preconditions: Car is has valid and exists
// Postconditions: Car is added sucesfully inserted
//                 into the table
bool CarDB::insert(Car car){
    // Defines variable that checks if variable insert sucessfully
    // which is assumed true until failure
    bool successfulInsert = true;

    // Checks if the car being insert has invalid id
    if (car.getDealer() > MAXID or car.getDealer() < MINID){
        // Doesen't insert and signals unsuccessful insert
        successfulInsert = false;
    }

    // Checks if the car being insert already exists
    else if (getCar(car.getModel(), car.getDealer()).getModel() == car.getModel() and
             getCar(car.getModel(), car.getDealer()).getDealer() == car.getDealer()){
        // Signals failed insert as car has alread exists 
        successfulInsert = false;
    }

    // Function inserts according to probing policy (quadratic
    // and double hash do not chagnge successful insert as the always 
    // successfull insert)
    else if (m_currProbing == QUADRATIC){
        quadraticProbingInsert(car);
        m_currentSize += 1;
    }

    else if (m_currProbing == DOUBLEHASH){
        doubleHashProbingInsert(car);
        m_currentSize += 1;
    }

    else if (m_currProbing == NONE){
        successfulInsert = noCollisionInsert(car);
        if (successfulInsert){m_currentSize += 1;}
    }

    // Checks the current load factor and rehashes if too high
    // or rehash has already begun and is continuing
    if (lambda() > float(0.5) or m_oldTable != nullptr){rehashTable();}

    // Return true/false depending on if insert was successful
    return successfulInsert;
}

// Name: remove
// Desc: Removes an input car if it exists in either
//       current or old table
// Preconditions: Car is valid and exists
// Postconditions: Care is tagged as deleted if it 
//                 exist and true returned, vice versa.
bool CarDB::remove(Car car){
    // Defined needed variables
    int index;

    // Starts by searching through current table
    if (m_currProbing == NONE){index = noCollisionSearchCurrent(car.getModel(), car.getDealer());}
    else if (m_currProbing == QUADRATIC){index = quadraticProbingSearchCurrent(car.getModel(), car.getDealer());}
    else if (m_currProbing == DOUBLEHASH){index = doubleHashProbingSearchCurrent(car.getModel(), car.getDealer());}

    // Checks if the car has been found
    if (index != -1){
        // Tags as deleted and increments deleted ratio
        m_currentTable[index].setUsed(false);
        m_currNumDeleted += 1;


        // Checks the current deleted factor and rehashes if too high
        // or continues if rehash has already begun
        if (deletedRatio() > float(0.8) or m_oldTable != nullptr){rehashTable();}

        // Returns true as there has been successful removal
        return true;
    }

    // Otherwise continues checking if currently in rehash
    // and need to check old
    if (m_oldTable != nullptr){
        // Performs the searches
        if (m_oldProbing == NONE){index = noCollisionSearchOld(car.getModel(), car.getDealer());}
        else if (m_oldProbing == QUADRATIC){index = quadraticProbingSearchOld(car.getModel(), car.getDealer());}
        else if (m_oldProbing == DOUBLEHASH){index = doubleHashProbingSearchOld(car.getModel(), car.getDealer());}
    }

    // Checks if the car has been found
    if (index != -1){
        // Tags as deleted
        m_currentTable[index].setUsed(false);

        // Checks the current deleted factor and rehashes if too high
        // or continues if rehash has already begun
        if (deletedRatio() > float(0.8) or m_oldTable != nullptr){rehashTable();}

        // Returns true as there has been successful removal
        return true;
    }

    // Otherwise checks the current deleted factor and rehashes if too high
    // or continues to rehash if hash already begun
    if (deletedRatio() > float(0.8) or m_oldTable != nullptr){rehashTable();}

    // Returns false as unsuccessful removal
    return false;
}

// Name: getCar
// Desc: Finds a car based off dealer and model
// Preconditions: User inputs dealer and model
// Postconditions: Returns car if it exeists otherwise
//                 an empty car object
Car CarDB::getCar(string model, int dealer) const{
    // Defined needed variable
    int index;

    // Starts by searching through current table
    if (m_currProbing == NONE){index = noCollisionSearchCurrent(model, dealer);}
    else if (m_currProbing == QUADRATIC){index = quadraticProbingSearchCurrent(model, dealer);}
    else if (m_currProbing == DOUBLEHASH){index = doubleHashProbingSearchCurrent(model, dealer);}

    // Checks if the car has been found
    if (index != -1){
        return m_currentTable[index];
    }

    // Otherwise continues checking if currently in rehash
    // and need to check old
    if (m_oldTable != nullptr){
        // Performs the searches
        if (m_oldProbing == NONE){index = noCollisionSearchOld(model, dealer);}
        else if (m_oldProbing == QUADRATIC){index = quadraticProbingSearchOld(model, dealer);}
        else if (m_oldProbing == DOUBLEHASH){index = doubleHashProbingSearchOld(model, dealer);}
    }

    // Returns the object if car found
    // Checks if the car has been found
    if (index != -1){
        return m_oldTable[index];
    }

    // Otherwise returns empty car
    Car emptyCar = Car();
    return emptyCar;
}

// Name: lambda
// Desc: Finds the load factor of the current hash table
// Preconditions: The table exists and is valid
// Postconditions: Returns accurately calculated load factor
float CarDB::lambda() const{
    // Returns the calcualation for lambda
    float size = m_currentSize;
    float cap = m_currentCap;
    return size/cap;
}

// Name: deletedRatio
// Desc: Finds delted ratio in comparison to used buckets
// Preconditions: The table exists and is valid
// Postconditions: Returns accurately calculated deleted ratio
float CarDB::deletedRatio() const {
    // Returns calculation for deleted ratio
    return float(m_currNumDeleted/m_currentSize);
}

// Name: dump
// Desc: Outputs data about table
// Preconditions: The table exists and is valid
// Postconditions: Succesfully outputs data
void CarDB::dump() const {
    cout << "Dump for the current table: " << endl;
    if (m_currentTable != nullptr)
        for (int i = 0; i < m_currentCap; i++) {
            cout << "[" << i << "] : " << m_currentTable[i] << endl;
        }
    cout << "Dump for the old table: " << endl;
    if (m_oldTable != nullptr)
        for (int i = 0; i < m_oldCap; i++) {
            cout << "[" << i << "] : " << m_oldTable[i] << endl;
        }
}

// Name: updateQuantity
// Desc: Checks car already exists in table and 
//       increments it if it does
// Preconditions: A valid number is input
// Postconditions: Bool is output respresnting  
//                 if number is prime or not
bool CarDB::updateQuantity(Car car, int quantity){
    // Defined needed variable
    int index;

    // Starts by searching through current table
    if (m_currProbing == NONE){index = noCollisionSearchCurrent(car.getModel(), car.getDealer());}
    else if (m_currProbing == QUADRATIC){index = quadraticProbingSearchCurrent(car.getModel(), car.getDealer());}
    else if (m_currProbing == DOUBLEHASH){index = doubleHashProbingSearchCurrent(car.getModel(), car.getDealer());}

    // Checks if the car has been found
    if (index != -1){
        // Updates quantity and returns true to signal
        // successful update
        m_currentTable[index].setQuantity(quantity);
        return true;
    }

    // Otherwise continues checking if currently in rehash
    // and need to check old
    if (m_oldTable != nullptr){
        // Performs the searches
        if (m_oldProbing == NONE){index = noCollisionSearchOld(car.getModel(), car.getDealer());}
        else if (m_oldProbing == QUADRATIC){index = quadraticProbingSearchOld(car.getModel(), car.getDealer());}
        else if (m_oldProbing == DOUBLEHASH){index = doubleHashProbingSearchOld(car.getModel(), car.getDealer());}
    }

    // Checks if the car has been found
    if (index != -1){
        // Updates quantity and returns true to signal
        // successful update
        m_oldTable[index].setQuantity(quantity);
        return true;
    }

    // Otherwise returns false as could not be updated
    // as it did not exist
    return false;
}

// Name: isPrime
// Desc: Checks if a number is a prime
// Preconditions: A valid number is input
// Postconditions: Bool is output respresnting  
//                 if number is prime or not
bool CarDB::isPrime(int number){
    bool result = true;
    for (int i = 2; i <= number / 2; ++i) {
        if (number % i == 0) {
            result = false;
            break;
        }
    }
    return result;
}

// Name: findNextPrime
// Desc: Function that takes in a prime number and returns
//       the next highest 
// Preconditions: Valid number is entetered
// Postconditions: Next highest prime is found
int CarDB::findNextPrime(int current){
    //we always stay within the range [MINPRIME-MAXPRIME]
    //the smallest prime starts at MINPRIME
    if (current < MINPRIME) current = MINPRIME-1;
    for (int i=current; i<MAXPRIME; i++) { 
        for (int j=2; j*j<=i; j++) {
            if (i % j == 0) 
                break;
            else if (j+1 > sqrt(i) && i != current) {
                return i;
            }
        }
    }
    //if a user tries to go over MAXPRIME
    return MAXPRIME;
}

// Name: quadraticProbingInsert
// Desc: Inserts a car and performs quadratic
//       probing if necessary
// Preconditions: Valid car is entered into valid table
// Postconditions: Car is inserted into correct bucket
void CarDB::quadraticProbingInsert(Car car){
    // Defines variable needed
    int loopCount = 0;
    int index = m_hash(car.getModel()) % m_currentCap;
    bool finishedInsert = false;

    // Runs a loop until open space is found and insert complete
    while (finishedInsert != true){
        // Checks if bucket is already filled
        if (!(m_currentTable[index] == EMPTY)){
            // Checks if variable has been flagged as deleted
            if (m_currentTable[index].getUsed() == false){
                // Replaces deleted with the new 
                // decrements num deleted then signals successful insert
                m_currentTable[index] = car;
                m_currNumDeleted -= 1;
                finishedInsert = true;
            }
        }

        // Checks if bucket is not filled
        if (m_currentTable[index] == EMPTY){
            // Fills bucket with passed through car
            // then signals successful insert
            m_currentTable[index] = car;
            finishedInsert = true;
        }

        // Calculate the next index and increments the count
        index = ((m_hash(car.getModel()) % m_currentCap) + (loopCount * loopCount)) % m_currentCap;
        loopCount += 1;
    }
}

// Name: doubleHashProbingInsert
// Desc: Inserts a car and performs double hash probing
//       if necessary
// Preconditions: Valid car is entered into valid table
// Postconditions: Car is inserted into correct bucket
void CarDB::doubleHashProbingInsert(Car car){
    // Defines variable needed
    int loopCount = 0;
    int index = m_hash(car.getModel()) % m_currentCap;
    bool finishedInsert = false;

    // Runs a loop until open space is found and insert complete
    while (finishedInsert != true){
        // Checks if bucket is already filled
        if (!(m_currentTable[index] == EMPTY)){
            // Checks if variable has been flagged as deleted
            if (m_currentTable[index].getUsed() == false){
                // Replaces the delted car with the new car
                // decrements num deleted then signals successful insert
                m_currentTable[index] = car;
                m_currNumDeleted -= 1;
                finishedInsert = true;
            }
        }

        // Checks if bucket is not filled
        if (m_currentTable[index] == EMPTY){
            // Fills bucket with passed through car
            // then signals successful insert
            m_currentTable[index] = car;
            finishedInsert = true;
        }

        // Calculate the next index and increments the count
        index = ((m_hash(car.getModel()) % m_currentCap) + loopCount * (11-(m_hash(car.getModel()) % 11))) % m_currentCap;
        loopCount += 1;
    }
}

// Name: noCollisionInsert
// Desc: Inserts a car into bucket and if theres collision 
//       does not insert at all
// Preconditions: Valid car is entered into valid table
// Postconditions: Car is inserted into bucket if space is
//                 availalable and isn't if not
bool CarDB::noCollisionInsert(Car car){
    // Defines variable to keep track if there was
    // successful insert
    bool successfulInsert = false;

    // Finds the index
    int index = m_hash(car.getModel()) % m_currentCap;

    // Checks if bucket is already filled
    if (!(m_currentTable[index] == EMPTY)){
        // Checks if variable has been flagged as deleted
        if (m_currentTable[index].getUsed() == false){
            // Replaces deleted with the new car
            // decrements num deleted then signals successful insert
            m_currentTable[index] = car;
            m_currNumDeleted -= 1;
            successfulInsert = true;
        }
    }

    // Checks if bucket is not filled
    if (m_currentTable[index] == EMPTY){
        // Fills bucket with passed through car
        // then signals successful insert
        m_currentTable[index] = car;
        successfulInsert = true;
    }

    // Returns result of insert
    return successfulInsert;
}

// Name: quadraticProbingSearchCurrent
// Desc: Searches for a car in m_curr with specific dealer
//       using quadratic probing 
// Preconditions: Car and dealer id are entered
// Postconditions: Returns index if found -1 if not
int CarDB::quadraticProbingSearchCurrent(string model, int dealer) const{
    // Defines variables needed
    int loopCount = 0;
    int index = m_hash(model) % m_currentCap;
    bool finishedSearch = false;

    // Runs a loop until car is found or find unfilled bucket
    while (finishedSearch != true){
        // Checks if dealer car pair doesen't exist
        if (m_currentTable[index] == EMPTY){
            // Returns -1 as pair could not be found
            return -1;
        }

        // Checks if the pair has been found and isn't
        // deleted
        if (m_currentTable[index].getModel() == model and 
            m_currentTable[index].getDealer() == dealer and
            m_currentTable[index].getUsed() == true){
            // Returns the index as its been found
            return index;
        }

        // Calculate the next index and increments the count
        index = ((m_hash(model) % m_currentCap) + (loopCount * loopCount)) % m_currentCap;
        loopCount += 1;
    }
    // Returns final calced index
    return index;
}

// Name: quadraticProbingSearchOld
// Desc: Searches for a car in m_oldTable with specific dealer
//       using quadratic probing 
// Preconditions: Car and dealer id are entered
// Postconditions: Returns index if found -1 if not
int CarDB::quadraticProbingSearchOld(string model, int dealer) const{
    // Defines variables needed
    int loopCount = 0;
    int index = m_hash(model) % m_oldCap;
    bool finishedSearch = false;

    // Runs a loop until car is found or find unfilled bucket
    while (finishedSearch != true){
        // Checks if dealer car pair doesen't exist
        if (m_oldTable[index] == EMPTY){
            // Returns -1 as pair doesen't exist
            return -1;
        }

        // Checks if the pair has been found and isn't
        // deleted
        if (m_oldTable[index].getModel() == model and 
            m_oldTable[index].getDealer() == dealer and
            m_oldTable[index].getUsed() == true){
            // Returns the index as its been found
            return index;
        }

        // Calculate the next index and increments the count
        index = ((m_hash(model) % m_oldCap) + (loopCount * loopCount)) % m_oldCap;
        loopCount += 1;
    }
    // Returns final calced index
    return index;
}

// Name: doubleHashProbingSearchCurrent
// Desc: Searches for a car with specific dealer in current
//       table using double hash probing if need be
// Preconditions: Car and dealer id are entered
// Postconditions: Returns index if found -1 if not
int CarDB::doubleHashProbingSearchCurrent(string model, int dealer) const{
    // Defines variables needed
    int loopCount = 0;
    int index = m_hash(model) % m_currentCap;
    bool finishedSearch = false;

    // Runs a loop until car is found or find unfilled bucket
    while (finishedSearch != true){
        // Checks if dealer car pair doesen't exist
        if (m_currentTable[index] == EMPTY){
            // Returns -1 as car dealer pair doesen't exist
            return -1;
        }

        // Checks if the pair has been found and isn't
        // deleted
        if (m_currentTable[index].getModel() == model and 
            m_currentTable[index].getDealer() == dealer and
            m_currentTable[index].getUsed() == true){
            // Returns the index as its been found
            return index;
        }

        // Calculate the next index and increments the count
        index = ((m_hash(model) % m_currentCap) + loopCount * (11-(m_hash(model) % 11))) % m_currentCap;
        loopCount += 1;
    }
    // Returns final calced index
    return index;
}

// Name: doubleHashProbingSearchOld
// Desc: Searches for a car with specific dealer in old
//       table using double hash probing if need be
// Preconditions: Car and dealer id are entered
// Postconditions: Returns index if found -1 if not
int CarDB::doubleHashProbingSearchOld(string model, int dealer) const{
    // Calculate the hash and begins from start
    int index = m_hash(model) % m_oldCap;
    int loopCount = 0;
    bool finishedSearch = false;

    // Runs a loop until car is found or find unfilled bucket
    while (finishedSearch != true){
        // Checks if dealer car pair doesen't exist
        if (m_oldTable[index] == EMPTY){
            // Returns -1 as pair doesen't exist
            return -1;
        }

        // Checks if the pair has been found and isn't
        // deleted
        if (m_oldTable[index].getModel() == model and 
            m_oldTable[index].getDealer() == dealer and
            m_oldTable[index].getUsed() == true){
            // Returns the car as its been found
            return index;
        }

        // Calculate the next index and increments the count
        index = ((m_hash(model) % m_oldCap) + loopCount * (11-(m_hash(model) % 11))) % m_oldCap;
        loopCount += 1;
    }
    // Returns final calced index
    return index;
}

// Name: noCollisionSearchCurrent
// Desc: Searches for a car in current when there is no 
//       collison handelling
// Preconditions: Car and dealer id are entered
// Postconditions: Returns index if found -1 if not
int CarDB::noCollisionSearchCurrent(string model, int dealer) const{
    // Finds the index
    int index = m_hash(model) % m_currentCap;

    // Checks if dealer car pair doesen't exist
    if (m_currentTable[index] == EMPTY){
        // Returns -1 as pair doesen't exist
        return -1;
    }

    // Checks if the pair has been found and isn't
    // deleted
    if (m_currentTable[index].getModel() == model and 
        m_currentTable[index].getDealer() == dealer and
        m_currentTable[index].getUsed() == true){
        // Returns the index as its been found
        return index;
    }

    // Returns -1 as car dealer pair could not be found
    return -1;
}

// Name: noCollisionSearchOld
// Desc: Searches for a car in old when there is no 
//       collison handelling
// Preconditions: Car and dealer id are entered
// Postconditions: Returns index if found -1 if not
int CarDB::noCollisionSearchOld(string model, int dealer) const{
    // Finds the index
    int index = m_hash(model) % m_oldCap;

    // Checks if dealer car pair doesen't exist
    if (m_oldTable[index] == EMPTY){
        // Returns -1 as pair doesen't exist
        return -1;
    }

    // Checks if the pair has been found and isn't
    // deleted
    if (m_oldTable[index].getModel() == model and 
        m_oldTable[index].getDealer() == dealer and
        m_oldTable[index].getUsed() == true){
        // Returns the index as its been found
        return index;
    }

    // Returns -1 as car dealer combo could not be found
    return -1;
}

// Name: rehashTable
// Desc: Rehashes table depending on if just begin rehashing
//       inbetween or finishing rehashing
// Preconditions: Valid table is being rehashed
// Postconditions: Based on progress 25% are successfully
//                 inserted
void CarDB::rehashTable(){
    // Checks if creating a new table
    if (m_oldTable == nullptr){
        // Makes curr policy new policy
        m_oldProbing = m_currProbing;
        m_currProbing = m_newPolicy;

        // Makes the current table the old table
        m_oldTable = m_currentTable;
        m_oldCap = m_currentCap;
        m_oldSize = m_currentSize;
        m_oldNumDeleted = m_currNumDeleted;

        // Calcs size of new table and creates it
        m_currentCap = findNextPrime((m_currentSize - m_currNumDeleted)*4);
        m_currentTable = new Car[m_currentCap];
        m_currentSize = 0;
        m_currNumDeleted = 0;

        // Fills current table with empty cars
        for (int i = 0; i < m_currentCap; i++){
            m_currentTable[i] = EMPTY;
        }

        // Inserts the first 25% of nodes and value adjusted
        // to keep track
        transferQuarterOfTable(0);
        m_oldNumDeleted = 1;
    }

    // Checks if currently rehashing a table
    else if (m_oldTable != nullptr){
        // Checks if rehashing final 25%
        if (m_oldNumDeleted == 3){
            // Transfers final quarter.
            transferQuarterOfTable(m_oldNumDeleted);

            // Deallocates table and sets to nullptr
            delete[] m_oldTable;
            m_oldTable = nullptr;
        }
        else{
            transferQuarterOfTable(m_oldNumDeleted);
            m_oldNumDeleted += 1;
        }
    }
}

// Name: transferQuarterOfTable
// Desc: Based off how many quarters of bucket have been
//       transferred, another quarter is doe
// Preconditions: A valid quarter is input to start at
// Postconditions: 25% of buckets transferred to table
void CarDB::transferQuarterOfTable(int quartersTransferred){
    // Calculate the start and end points for loop through hash
    int startPoint = int(float(0.25) * float(quartersTransferred) * float(m_oldCap));
    int endPoint = int(float((quartersTransferred + 1)) * float(0.25) * float(m_oldCap));

    // Loops through the hash table
    for (int i = startPoint; i < endPoint; i++){
        // Checks if at filled bucket
        if (!(m_oldTable[i] == EMPTY)){
            // Checks if at bucket car isn't deleted
            if (m_oldTable[i].getUsed() == true){
                // inserts car to new table and increments size
                if (m_currProbing == QUADRATIC){
                    quadraticProbingInsert(m_oldTable[i]);
                    m_currentSize += 1;}

                else if (m_currProbing == DOUBLEHASH){
                    doubleHashProbingInsert(m_oldTable[i]);
                    m_currentSize += 1;
                }

                else if (m_currProbing == NONE){
                    if (noCollisionInsert(m_oldTable[i])){
                        m_currentSize += 1;
                    }
                }
            }
        }
    }
}

// Name: operator<< (overloaded output operator)
// Desc: Successfully displays info about car
// Preconditions: Valid car is entered
// Postconditions: Car is sucesfully displayed
ostream& operator<<(ostream& sout, const Car &car ) {
    if (!car.m_model.empty())
        sout << car.m_model << " (" << car.m_dealer << "," << car.m_quantity<< ")";
    else
        sout << "";
  return sout;
}

// Name: operator== (overloaded equals operator)
// Desc: Successfully sets a car equal to right hand side
// Preconditions: Valid car is entered
// Postconditions: Car is sucesfully copied
bool operator==(const Car& lhs, const Car& rhs){
    // since the uniqueness of an object is defined by model and delaer
    // the equality operator considers only those two criteria
    return ((lhs.m_model == rhs.m_model) && (lhs.m_dealer == rhs.m_dealer));
}