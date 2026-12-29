struct cIGZUnknown {
    virtual bool QueryInterface(unsigned int, void **);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
};

struct cISC4Lot : cIGZUnknown {
    virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void vfn_0x2c();
    virtual unsigned int GetFlags() const;
};

struct cS3DVector3;
struct cISC4LotManager : cIGZUnknown {
    virtual bool Init();
    virtual bool Shutdown();
    virtual cISC4Lot *GetLot(int, int, bool);
    virtual cISC4Lot *GetLot(const cS3DVector3 &);
};

struct cISTETerrain : cIGZUnknown {
    virtual bool Init();
    virtual bool Shutdown();
    virtual bool IsInitialized();
    virtual unsigned int CellWidth();
    virtual unsigned int CellCountX();
    virtual unsigned int CellCountZ();
};

struct cSC4LotRetainingWallModel {
    char pad_0x00[0x78];
    signed char mSide;

    bool SegmentIsAdjacentToFlatLot(int, int, cISC4LotManager *, cISTETerrain *);
};

#pragma code_seg(".text$005E1240")
bool cSC4LotRetainingWallModel::SegmentIsAdjacentToFlatLot(
    int x, int z, cISC4LotManager *lots, cISTETerrain *terrain)
{
    int cellZ = z, cellX = x;
    int width = terrain->CellCountX();
    z = terrain->CellCountZ();

    if (mSide != 0) {
        if (mSide == 3)
            --cellX;
    } else {
        --cellZ;
    }

    if (cellX < 0 || cellZ < 0 || cellX >= width || cellZ >= z)
        return false;

    cISC4Lot *lot = lots->GetLot(cellX, cellZ, false);
    if (!lot)
        return false;

    return (lot->GetFlags() & 1) != 0;
}
#pragma code_seg()
// submitted: hatingusernames; model GPT-6
// fixes-bug: The old slot 0x30 declaration returns bool, which cannot represent the lot flag mask. Use unsigned int GetFlags() const and test bit zero so other flags alone do not mark a flat lot.
// improves: 005E1240
