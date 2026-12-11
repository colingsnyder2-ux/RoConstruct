// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
static void* g_arr[4];
static int g_count;
void f(void* p)
{
    --g_count;
    for (int i = 0; i < 4; i++) {
        if (g_arr[i] == p) {
            for (int j = i; j < 3; j++)
                g_arr[j] = g_arr[j + 1];
            g_arr[3] = 0;
            return;
        }
    }
}

