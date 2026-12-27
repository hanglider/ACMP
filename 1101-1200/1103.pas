program qq;
Type flag=array[1..1000]of boolean;
     mass=array[1..1000]of integer;
Var f:flag;
    m:mass;
    n,i,a,b,k,j,g:integer;
Begin
readln(n,a,b);
i:=a;
j:=1;
k:=1;
f[a]:=true;
if (b-a)>0
then begin
     while i>1 do
     begin   
        if (i-2)>=1
        then begin i:=i-2; m[j]:=-2; inc(j); end
        else begin i:=i-1; m[j]:=-1; inc(j); end;
        f[i]:=true;
        inc(k);
     end;
     while (i<n)and(k<n) do
     begin
        if i<b
        then begin
        if (f[i+1]=false)and((i+1<>b)or(k=n-1))
        then Begin i:=i+1; inc(k); m[j]:=1; inc(j); end
        else Begin
                if (f[i+2]=false)and((i+2<>b)or(k=n-1))and(i+2<=n)
                then Begin i:=i+2; inc(k); m[j]:=2; inc(j); end
                else begin writeln('0'); exit; end;
        end;
        end
        else begin
        if (f[i+2]=false)and((i+1<>b)or(k=n-1))and(i+2<=n)
        then Begin i:=i+2; inc(k); m[j]:=2; inc(j); end
        else Begin
                if (f[i+1]=false)and((i+1<>b)or(k=n-1))
                then Begin i:=i+1; inc(k); m[j]:=1; inc(j); end
                else begin writeln('0'); exit; end;
        end;
        end;
        f[i]:=true;
     end;
     while i>b do
     begin
        if (f[i-1]=false)
        then Begin i:=i-1; inc(k); m[j]:=-1; inc(j); end
        else Begin
                if (f[i-2]=false)
                then Begin i:=i-2; inc(k); m[j]:=-2; inc(j); end
                else begin writeln('0'); exit; end;
        end;
        f[i]:=true;
     end;
end
else begin
     while i<n do
     begin   
        if (i+2)<=n
        then Begin i:=i+2; m[j]:=2; inc(j); end
        else Begin i:=i+1; m[j]:=1; inc(j); end;
        f[i]:=true;
        inc(k);
     end;
     while (i>1)and(k<n) do
     begin
       if i>b
       then begin
        if (f[i-1]=false)and((i-1<>b)or(k=n-1))
        then Begin i:=i-1; inc(k); m[j]:=-1; inc(j); end
        else Begin
                if (f[i-2]=false)and((i-2<>b)or(k=n-1))and(i-2>=1)
                then Begin i:=i-2; inc(k); m[j]:=-2; inc(j); end
                else begin writeln('0'); exit; end;
        end;
        end
        else begin
          if (f[i-2]=false)and((i-2<>b)or(k=n-1))and(i-2>=1)
        then Begin i:=i-2; inc(k); m[j]:=-2; inc(j); end
        else Begin
                if (f[i-1]=false)and((i-1<>b)or(k=n-1))
                then Begin i:=i-1; inc(k); m[j]:=-1; inc(j); end
                else begin writeln('0'); exit; end;
        end;
        end;
        f[i]:=true;
     end;
     while (i<b) do
     begin
        if (f[i+1]=false)
        then Begin i:=i+1; inc(k); m[j]:=1; inc(j); end
        else Begin
                if (f[i+2]=false)
                then Begin i:=i+2; inc(k); m[j]:=2; inc(j); end
                else begin writeln('0'); exit; end;
        end;
        f[i]:=true;
     end;
end;  
for g:=1 to n-1 do
  writeln(m[g]);
end.    