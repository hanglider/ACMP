begin
  var n:=readlninteger;
  var g:integer;
  var max:=1;
  for var i:=1 to n.sqrt.Trunc do
  begin
    g:=i*i;    
    if (n mod g = 0) and (g>max) then max:=g
  end;
  Print(max)
end.