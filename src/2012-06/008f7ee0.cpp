// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Track
{
    char pad[0xa8];
    double t0;
    double v0;
    double t1;
    double v1;

    double eval(double t) const;
    void fadeOut(float now, float dur);
    void adjust(float now, float target, float dur);
};

double Track::eval(double t) const
{
    if (t >= t1)
        return v1;
    if (t <= t0)
        return v0;
    double inv = 1.0 / (t1 - t0);
    return (t - t0) * inv * v1 + (t1 - t) * inv * v0;
}

void Track::fadeOut(float now, float dur)
{
    t0 = now;
    v0 = eval(now);
    t1 = now + dur;
    v1 = 0.0;
}

void Track::adjust(float now, float target, float dur)
{
    t0 = now;
    v0 = eval(now);
    t1 = now + dur;
    v1 = target;
}