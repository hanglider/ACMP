begin
  var n:int64;
  Readln(n);
  n+=9;
  if n mod 3<>0 then begin
    Print('error');
    halt(0)
  end;
  n:=n div 3;
  n-=6;
 if n mod 3<>0 then begin
    Print('error');
    halt(0)
  end;
  Print(n /3)
end.