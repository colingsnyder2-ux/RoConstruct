import unittest
import tempfile
from pathlib import Path

import browser_source_compat


class ProbeSourceCompatTest(unittest.TestCase):
    def test_unifies_missing_helper_return_type_in_browser_copy(self):
        source = 'void __fastcall fn_005410b0(void* self, int unusedEdx);\n'
        patched = browser_source_compat.patch_browser_source(
            'AutoRecover_0053f340.cpp', source)
        self.assertEqual(patched,
                         'int __fastcall fn_005410b0(void* self, int unusedEdx);\n')
        self.assertEqual(source,
                         'void __fastcall fn_005410b0(void* self, int unusedEdx);\n')

    def test_leaves_other_browser_sources_unchanged(self):
        source = 'void __fastcall fn_005410b0(void* self, int unusedEdx);\n'
        self.assertEqual(browser_source_compat.patch_browser_source('Other.cpp', source), source)

    def test_uses_actual_single_this_argument_for_vector_hash_code(self):
        sources = {
            'AutoRecover_004e5c70.cpp': (
                'extern "C" unsigned __fastcall fn_005183a0(const float* v, int unusedEdx);\n'
                'fn_005183a0(v, 0);\n'),
            'AutoRecover_004e7630.cpp': (
                'extern "C" unsigned __fastcall fn_005183a0(const void* vec, int unusedEdx);\n'
                'fn_005183a0(key, 0);\n'),
        }
        for name, source in sources.items():
            with self.subTest(name=name):
                patched = browser_source_compat.patch_browser_source(name, source)
                self.assertNotIn('fn_005183a0(const float* v, int unusedEdx)', patched)
                self.assertNotIn('fn_005183a0(const void* vec, int unusedEdx)', patched)
                self.assertNotIn('fn_005183a0(v, 0)', patched)
                self.assertNotIn('fn_005183a0(key, 0)', patched)

    def test_stages_patched_copy_without_changing_native_source(self):
        source = ('extern "C" unsigned __fastcall '
                  'fn_005183a0(const float* v, int unusedEdx);\n'
                  'fn_005183a0(v, 0);\n')
        with tempfile.TemporaryDirectory() as directory:
            original = Path(directory) / 'AutoRecover_004e5c70.cpp'
            original.write_text(source)
            staged = browser_source_compat.stage_browser_source(
                original.name, original, Path(directory) / 'out')
            self.assertEqual(original.read_text(), source)
            self.assertIn('fn_005183a0(const float* v);', staged.read_text())
            self.assertIn('fn_005183a0(v);', staged.read_text())

    def test_initializer_declares_singleton_getter_return_type(self):
        source = ('void sub_005c8aa0(); void sub_005c8b00();\n'
                  'struct InitB { InitB() { sub_005c8b00(); } };\n')
        patched = browser_source_compat.patch_browser_source('StaticInitX5.cpp', source)
        self.assertIn('void* sub_005c8b00();', patched)
        self.assertIn('sub_005c8b00();', patched)

    def test_table_resize_return_type_is_void(self):
        source = ('extern "C" int __fastcall '
                  'fn_004e5e10(void* self, int unusedEdx, int newSize);\n'
                  'fn_004e5e10(self, 0, newSize);\n')
        patched = browser_source_compat.patch_browser_source(
            'AutoRecover_004e9890.cpp', source)
        self.assertIn('extern "C" void __fastcall fn_004e5e10', patched)
        self.assertIn('fn_004e5e10(self, 0, newSize);', patched)

    def test_reference_pointer_copy_constructor_returns_void(self):
        for name, source in (
                ('AutoRecover_00547610.cpp',
                 'void* __fastcall fn_004f0820(void* self, int edx, void* other);\n'),
                ('AutoRecover_00551400.cpp',
                 'extern "C" void* __fastcall fn_004f0820(void* self, int unusedEdx, void* src);\n'
                 'extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);\n'
                 'fn_0054bf70(arg1, 0);\n'
                 'extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);\n'
                 'fn_004f0810(self, 0);\n'),
                ('AutoRecover_005526e0.cpp',
                 'extern "C" TexturePtr* __fastcall fn_004f0820(TexturePtr* self, int unusedEdx, const TexturePtr* other);\n'),
                ('AutoRecover_00552720.cpp',
                 'extern "C" TexPtr* __fastcall fn_004f0820(TexPtr* self, int unusedEdx, const TexPtr* src);\n'),
                ('AutoRecover_00548cb0.cpp',
                 'extern "C" RefPtr* __fastcall fn_004f0820(RefPtr* self, int unusedEdx, const RefPtr* src);\n')):
            with self.subTest(name=name):
                self.assertIn('void __fastcall fn_004f0820',
                              browser_source_compat.patch_browser_source(name, source))

    def test_tree_iterator_accessor_uses_receiver_only(self):
        source = ('extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);\n'
                  'int node = fn_0054bf70(&it, 0);\n')
        patched = browser_source_compat.patch_browser_source(
            'AutoRecover_00540830.cpp', source)
        self.assertIn('fn_0054bf70(void* self);', patched)
        self.assertIn('fn_0054bf70(&it);', patched)
        self.assertNotIn('fn_0054bf70(&it, 0)', patched)

    def test_tree_erase_caller_uses_receiver_only(self):
        source = ('NodePtr   __fastcall fn_0054bf70(TreeIter* self, int unusedEdx);\n' +
                  'int       __fastcall fn_00542660(TreeIter* self, int unusedEdx);\n' +
                  'fn_0054bf70(WHERE, 0);\n' * 3)
        patched = browser_source_compat.patch_browser_source(
            'AutoRecover_00544780.cpp', source)
        self.assertIn('fn_0054bf70(TreeIter* self);', patched)
        self.assertEqual(patched.count('fn_0054bf70(WHERE);'), 3)

    def test_signal_connect_passes_complete_boost_connect_slot_arguments(self):
        source = ('extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, '
                  'ConnectionRet* ret, void* groupArg, StoredGroup* group);\n'
                  'fn_0056a900(self->impl, 0, ret, &in_slot, &group);\n')
        patched = browser_source_compat.patch_browser_source(
            'AutoRecover_0048e170.cpp', source)
        self.assertIn('ConnectionRet* ret, void* slot, StoredGroup* group, '
                      'void* dataPx, void* dataPn, int at);', patched)
        self.assertIn('fn_0056a900(self->impl, 0, ret, &slotFunction, &group, '
                      'data.px, data.pn, at);', patched)

    def test_signal_group_connect_passes_complete_boost_arguments(self):
        source = ('extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, '
                  'void* ret, void* slotData, void* any);\n'
                  'fn_0056a900(self->signal, 0, ret, sharedData.a, &sc);\n')
        patched = browser_source_compat.patch_browser_source(
            'AutoRecover_004d81c0.cpp', source)
        self.assertIn('void* ret, void* slotAny, void* name, void* dataPx, '
                      'void* dataPn, int at);', patched)
        self.assertIn('fn_0056a900(self->signal, 0, ret, any, &sc, sharedData.a, '
                      'sharedData.b, (int)unused4);', patched)


if __name__ == '__main__':
    unittest.main()
