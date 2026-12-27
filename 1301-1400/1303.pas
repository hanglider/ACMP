##
var k:=readlninteger;
var t := new List<integer>; 
for var p := 1 to 1 do
begin
  var s := readlnstring;
  var f := true;
  var q := new Stack<char>;
  for var i := 1 to s.Length do
  begin
    if (q.Count = 0) and ((s[i] = '}') or (s[i] = ')') or (s[i] = ']'))
      then begin f := false; break end;
    if (s[i] = '{') or (s[i] = '(') or (s[i] = '[') then q.Push(s[i]);
    if (s[i] = ']') and (q.Peek = '[') then q.Pop; 
    if (s[i] = ')') and (q.Peek = '(') then q.Pop; 
    if (s[i] = '}') and (q.Peek = '{') then q.Pop; 
  end;
  if q.Count <> 0 then f := false;
  if not(f) then print('No') else print('Yes');
  halt(0);
  if f then t.Add(0) else t.Add(1);
end;
