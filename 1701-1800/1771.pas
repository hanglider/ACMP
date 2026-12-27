program ff;
var k,a,b,x,y,sum1,sum2,ans:int64;
begin
  readln(k);
  readln(a,x);
  readln(b,y);
  sum1 := x*(k-a) + max(0,y*(k-a-b));
  sum2 := y*(k-b) + max(0,x*(k-a-b));
  ans := max(sum1,sum2);
  ans := max(ans,0);
 write(ans);
end.