// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
float f(float x)
{
    if (x < 0.05f) return 0.28f;
    if (x < 0.26f) return 0.42f;
    if (x < 0.51f) return 0.57f;
    if (x < 0.76f) return 0.8f;
    return 1.0f;
}