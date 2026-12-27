begin
  var n := readlninteger;
  var k := readlninteger;
  var res := 0;
  while n > 0 do
  begin
    if n mod k = 0 then begin
      n := n div k;
      inc(res)
    end else begin
      res += n mod k;
      n -= n mod k;
    end;
  end;
  res.print;
end.