template<class T> struct SC4CellRegion {
    T x1, z1, x2, z2;
};

typedef SC4CellRegion<int> CellRegion;
bool __cdecl RegionsDiffer_004461C0(const CellRegion *, const CellRegion *);

struct cIGZUnknown {
    virtual bool QueryInterface(unsigned int, void **);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
};

struct cISC4TutorialTask : cIGZUnknown {
    virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual const CellRegion &GetRequiredRegion();
};

struct cISC4TutorialSystem : cIGZUnknown {
    virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual bool IsTutorial();
    virtual void vfn_0x24();
    virtual cISC4TutorialTask *GetCurrentTask();
    virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual void vfn_0x38();
    virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual void vfn_0x48(bool);
};

struct cISC4ZoneManager : cIGZUnknown {
    virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual bool PlaceZone(CellRegion &, int, bool, bool, bool, bool, bool,
                           __int64 *, int *, int);
};

extern cISC4TutorialSystem *DAT_00b43d38;

struct cSC4ViewInputControlZone {
    char pad_0x00[0x30];
    cISC4ZoneManager *zoneManager;
    char pad_0x34[8];
    int currentZoneType;
    char pad_0x40[4];
    CellRegion savedRegion;

    bool PlaceZone(int, CellRegion &, bool, bool, __int64 *, int *);
};

#pragma code_seg(".text$004DA7A0")
bool cSC4ViewInputControlZone::PlaceZone(int zoneType, CellRegion &region,
    bool saveRegion, bool option, __int64 *cost, int *result)
{
    cISC4TutorialSystem *tutorial = DAT_00b43d38;
    cISC4TutorialTask *task;
    const CellRegion *required;
    if (tutorial && tutorial->IsTutorial() &&
        (task = tutorial->GetCurrentTask()) != 0 &&
        (required = &task->GetRequiredRegion())->x1 >= 0) {
        if (saveRegion || RegionsDiffer_004461C0(required, &region)) {
            tutorial->vfn_0x48(true);
            return false;
        }
    } else if (saveRegion) {
        savedRegion.x1 = region.x1;
        savedRegion.z1 = region.z1;
        savedRegion.x2 = region.x2;
        savedRegion.z2 = region.z2;
    }

    int selectedType = currentZoneType;
    return zoneManager->PlaceZone(region, zoneType, true, false, true, option,
                                  selectedType != 0, cost, result, 0);
}
#pragma code_seg()
// submitted: hatingusernames; model GPT-6
// improves: 004DA7A0
// cleaner: Replace generated placeholders with tutorial and zone manager interfaces, typed cell regions and the region comparison identified at 004461C0.
