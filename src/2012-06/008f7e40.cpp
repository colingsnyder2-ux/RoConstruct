// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE
struct Track
{
    char pad[0x90];
    double f90, f98, fa0, fa8, fb0, fb8, fc0, fc8;
    void set(float a1, float a2, float a3, float a4);
};

void Track::set(float a1, float a2, float a3, float a4)
{
    if (a1 > f90) {
        f90 = a1;
        fa8 = a1;
        fb0 = 0.0;
        fb8 = a1 + a2;
        fc0 = a3;
        f98 = a4;
        fc8 = 0.0;
    }
}