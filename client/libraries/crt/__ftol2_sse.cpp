// __ftol2_sse.cpp
// Part of the C runtime.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

extern "C" int __sse2_available;

extern "C" __declspec(naked) void _ftol2_sse()
{
	__asm {
		cmp dword ptr [__sse2_available], 0
			je L_ftol2
			L_pentium4:
		push ebp
			mov ebp, esp
			sub esp, 8
			and esp, 0FFFFFFF8h
			fstp qword ptr [esp]
			cvttsd2si eax, qword ptr [esp]
			leave
			ret
			cmp dword ptr [__sse2_available], 0
			je L_ftol2
			sub esp, 4
			fnstcw word ptr [esp]
			pop eax
			and ax, 7Fh
			cmp ax, 7Fh
			je L_pentium4
			L_ftol2:
		push ebp
			mov ebp, esp
			sub esp, 20h
			and esp, 0FFFFFFF0h
			fld st(0)
			fst dword ptr [esp + 18h]
			fistp qword ptr [esp + 10h]
			fild qword ptr [esp + 10h]
			mov edx, dword ptr [esp + 18h]
			mov eax, dword ptr [esp + 10h]
			test eax, eax
			je L_zero
			L_nonzero:
		fsubp st(1), st(0)
			test edx, edx
			jns L_pos
			fstp dword ptr [esp]
			mov ecx, dword ptr [esp]
			xor ecx, 80000000h
			add ecx, 7FFFFFFFh
			adc eax, 0
			mov edx, dword ptr [esp + 14h]
			adc edx, 0
			jmp L_done
			L_pos:
		fstp dword ptr [esp]
			mov ecx, dword ptr [esp]
			add ecx, 7FFFFFFFh
			sbb eax, 0
			mov edx, dword ptr [esp + 14h]
			sbb edx, 0
			jmp L_done
			L_zero:
		mov edx, dword ptr [esp + 14h]
			test edx, 7FFFFFFFh
			jne L_nonzero
			fstp dword ptr [esp + 18h]
			fstp dword ptr [esp + 18h]
			L_done:
		leave
			ret
	}
}

extern "C" __declspec(naked) void _ftol2_pentium4()
{
	__asm {
		push ebp
			mov ebp, esp
			sub esp, 8
			and esp, 0FFFFFFF8h
			fstp qword ptr [esp]
			cvttsd2si eax, qword ptr [esp]
			leave
			ret
	}
}

extern "C" __declspec(naked) void _ftol2()
{
	__asm {
		push ebp
			mov ebp, esp
			sub esp, 20h
			and esp, 0FFFFFFF0h
			fld st(0)
			fst dword ptr [esp + 18h]
			fistp qword ptr [esp + 10h]
			fild qword ptr [esp + 10h]
			mov edx, dword ptr [esp + 18h]
			mov eax, dword ptr [esp + 10h]
			test eax, eax
			je L2_zero
			L2_nonzero:
		fsubp st(1), st(0)
			test edx, edx
			jns L2_pos
			fstp dword ptr [esp]
			mov ecx, dword ptr [esp]
			xor ecx, 80000000h
			add ecx, 7FFFFFFFh
			adc eax, 0
			mov edx, dword ptr [esp + 14h]
			adc edx, 0
			jmp L2_done
			L2_pos:
		fstp dword ptr [esp]
			mov ecx, dword ptr [esp]
			add ecx, 7FFFFFFFh
			sbb eax, 0
			mov edx, dword ptr [esp + 14h]
			sbb edx, 0
			jmp L2_done
			L2_zero:
		mov edx, dword ptr [esp + 14h]
			test edx, 7FFFFFFFh
			jne L2_nonzero
			fstp dword ptr [esp + 18h]
			fstp dword ptr [esp + 18h]
			L2_done:
		leave
			ret
	}
}

extern "C" __declspec(naked) void _ftol2_sse_excpt()
{
	__asm {
		cmp dword ptr [__sse2_available], 0
			je _ftol2
			sub esp, 4
			fnstcw word ptr [esp]
			pop eax
			and ax, 7Fh
			cmp ax, 7Fh
			je _ftol2_pentium4
			jmp _ftol2
	}
}
