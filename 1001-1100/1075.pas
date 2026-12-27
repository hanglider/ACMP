##
var a:=readarrinteger(11);
readln;
var k:integer;
var b:=readarrinteger(11);
for var i:=0 to a.High do
  if a[i]<b[i] then inc(k) else dec(k);
if k>0 then Print('First') else Print('Second')
