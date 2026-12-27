begin
  var n:=readinteger;
  var c:Biginteger :=5;
  var g:Biginteger :=5; //предыдущая елка
  if n=0 then begin
    Print('0');
    halt(0)
  end;
  if n=1 then begin
     Print('5')
  end else begin
  for var i:=2 to n do
    begin      
     c+=g;
     c+=2*(i+1);
     g+=2*(i+1)
   end;
  c.print
  end
end.