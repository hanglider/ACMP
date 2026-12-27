begin
  var a:=new string[10];
  a[0]:='#### ## ## ####';
  a[1]:='  # ### #  #  #';
  a[2]:='###  #####  ###';
  a[3]:='###  ####  ####';
  a[4]:='# ## ####  #  #';
  a[5]:='####  ###  ####';
  a[6]:='####  #### ####';
  a[7]:='###  #  #  #  #';
  a[8]:='#### ##### ####';
  a[9]:='#### ####  ####';
  var n:=readlninteger;
  var s:=a[n];
  for var i:=1 to s.Length do
  begin
    if i mod 3 = 0 then Writeln(s[i]) else Write(s[i])
  end;
end.