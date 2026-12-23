// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: 004117b0 / 0045aef0 / 005834b0 are anonymous member-address getters (lea eax,[ecx+N]; ret);
extern "C" {
	void* __fastcall fn_004117b0(char* self, int edx) { return self + 0x110; }
	void* __fastcall fn_0045aef0(char* self, int edx) { return self + 0x1a4; }
	void* __fastcall fn_005834b0(char* self, int edx) { return self + 0x1b0; }
	float __fastcall fn_004d6fe0(char* self, int edx) { return *(float*)(self + 0x288); }
	void  __fastcall fn_004d6f80(char* self, int edx, float* out) {
		out[0] = *(float*)(self + 0x270);
		out[1] = *(float*)(self + 0x274);
		out[2] = *(float*)(self + 0x278);
	}
}
