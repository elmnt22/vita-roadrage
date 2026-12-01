#ifndef GAME_DBLOADER_H
#define GAME_DBLOADER_H

// TODO(header): Task (same layout/slot names as the block in game/CGameControllerSystem.h;
// slot 5 takes four arguments, see DBLoader::fn_80005E88)
#ifndef GAME_TASK_TODO_DECLARED
#define GAME_TASK_TODO_DECLARED
class Task {
public:
    Task() {}
    virtual ~Task() {}
    virtual void fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state) = 0;
    virtual void fn_80006978() = 0;
    virtual void fn_80005E4C() = 0;
    virtual bool fn_8000697C() = 0;
    virtual void fn_80005E88(unsigned int, unsigned int, unsigned int newState, unsigned int oldState) = 0;
    virtual const char* GetName() { return 0; }
};
#endif

// TODO(header): VehicleDB (game/VehicleDB.cpp, size 0x100)
class VehicleDB {
public:
    VehicleDB();
    virtual ~VehicleDB();
};

// TODO(header): CharacterDB (size 0x54)
class CharacterDB {
public:
    CharacterDB();
    virtual ~CharacterDB();
};

// size 0x128
class DBLoader : public Task {
public:
    DBLoader();
    void fn_8000A96C();
    virtual ~DBLoader();
    void fn_8000AA5C();
    virtual void fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state) {}
    virtual void fn_80006978() {}
    virtual void fn_80005E4C();
    virtual bool fn_8000697C();
    virtual void fn_80005E88(unsigned int, unsigned int, unsigned int newState, unsigned int oldState);
    virtual const char* GetName() { return "DB Loader"; }

    void LoadVehicleDB(int pos, const char* file);
    void FreeVehicles();
    const char* fn_8000B33C(int index);
    VehicleDB* GetVehiclePtr(int pos);
    void LoadCharacterDB(const char* file);
    void FreeCharacters();
    bool fn_8000B4BC();
    CharacterDB* GetCharacterDBPtr(int pos);
    void SetCurrentCharacterDBPosition(int pos);
    bool fn_8000B5C8(int id);

    void* m_console;                 // 0x4
    char m_vehicleFiles[4][25];      // 0x8
    VehicleDB* m_vehicles[4];        // 0x6C
    int m_currentVehicle;            // 0x7C
    char m_characterFile[0x1C];      // 0x80
    CharacterDB* m_characters[34];   // 0x9C
    int m_currentCharacter;          // 0x124
};

#endif
