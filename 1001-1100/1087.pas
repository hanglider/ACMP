##
var s:=readlnstring;
var s1:=readlnstring;
if s=s1 then begin
  Print('draw');
  halt(0);
end;
if (s='paper') and  (s1='rock') then Print('first');
if (s='rock') and (s1='paper') then Print('second');
if (s='rock') and (s1='scissors') then Print('first');
if (s1='rock') and (s='scissors') then Print('second');
if (s='paper') and (s1='scissors') then Print('second');
if (s1='paper') and (s='scissors') then Print('first')