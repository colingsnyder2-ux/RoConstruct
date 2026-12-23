// =============================================================================
// __ftol2_sse.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/libraries/crt/__ftol2_sse.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
