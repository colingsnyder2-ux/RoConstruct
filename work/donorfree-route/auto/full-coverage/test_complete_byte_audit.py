import unittest
from complete_byte_audit import paint,compare_bytes
class ByteTests(unittest.TestCase):
 def test_partition_covers_original_and_extra(self):
  labels=bytearray(4);paint(labels,1,3,2)
  result=compare_bytes(b'abcd',b'axcdZZ',labels,{0:'other',2:'code'})
  self.assertEqual(result['groups']['other'],{'total':2,'equal':2,'different':0,'missing':0})
  self.assertEqual(result['groups']['code'],{'total':2,'equal':1,'different':1,'missing':0})
  self.assertEqual(result['rebuilt_extra_bytes'],2)
 def test_missing_is_not_equality(self):
  result=compare_bytes(b'abc',b'a',bytearray(3),{0:'other'})
  self.assertEqual(result['groups']['other'],{'total':3,'equal':1,'different':0,'missing':2})
 def test_paint_clips(self):
  data=bytearray(4);paint(data,-5,2,3);paint(data,3,8,4)
  self.assertEqual(list(data),[3,3,0,4])
if __name__=='__main__':unittest.main()
