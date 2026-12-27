begin
  var n := readlninteger;
  var k := n mod 4;
  if (k = 0) then Write('+--+' * (n div 4));
  if (k = 3) then Write('++-', '+--+' * (n div 4));
  if (k = 1) or (k = 2) then Write('IMPOSSIBLE');
end.