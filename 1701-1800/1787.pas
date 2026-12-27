begin
  var s:=readlnint64;
  var n:=readlnint64;
  var f,ruk,chem:int64;
  loop n do
  begin
    readln(f);
    if f<=s-ruk then ruk+=f else chem+=f
  end;
  Print(ruk,chem)
end.