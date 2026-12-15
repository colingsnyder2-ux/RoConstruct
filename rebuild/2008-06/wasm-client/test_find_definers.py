import unittest

import find_definers


class FindDefinersTest(unittest.TestCase):
    def test_batched_nm_output_maps_windows_paths_to_object_symbols(self):
        output = (
            'C:\\build\\One.o: 00000001 T RBX::One::first()\n'
            'C:\\build\\Two.o: 00000002 W RBX::Two::second()\n'
        )
        self.assertEqual(find_definers.parse_nm_output(output), {
            'One': {'RBX::One::first()'},
            'Two': {'RBX::Two::second()'},
        })


if __name__ == '__main__':
    unittest.main()
