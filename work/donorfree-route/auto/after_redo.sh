cd /c/Users/colin/RoConstruct/work/donorfree-route
while ! grep -q "^== done" auto/redo.txt 2>/dev/null; do sleep 30; done
echo "== relink with reconverted analogs $(date +%H:%M)"
ROC_LINK_ALL=1 python fixloop.py 2>&1
echo "== stubhits $(date +%H:%M)"
python stubhits.py 40 2>&1 | tail -3
echo "== done $(date +%H:%M)"
