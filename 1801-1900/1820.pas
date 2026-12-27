begin
  var (n,x):=readlninteger2;
  var a:=readarrinteger(n);
  var f:=true;
  for var i:=0 to a.High do
    if a[i]>x then f :=false;
  if not f then Print('NO') else Print('YES')
end.