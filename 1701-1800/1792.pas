begin
  var a:=new smallint[4];
  for var i:=0 to 3 do
    readln(a[i]);
  a.Sort;
  Print(a[0]*a[1]+a[2]*a[3])
end.