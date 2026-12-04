# test

## 乘法
$h(x) = f(x) \times g(x) = x^{13}+x^{11}+x^9+x^6+x^5+x^4+x^3+1$
<br><br>

$$
\def\arraystretch{1.5}
\begin{array}{rrrrrrrrrrrrrrr}
 & & & & & & & & x^6 & & +x^4 & & +x^2 & +x & +1\\
 & & & & & & \times & x^7 & & & & & & +x & +1\\
\hline
 & & & & & & & & x^6 & & +x^4 & & +x^2 & +x & +1\\
 & & & & & & & x^7 & & +x^5 & & +x^3 & +x^2 & +x & \\
+ & x^{13} & & +x^{11} & & +x^9 & +x^8 & +x^7 & & & & & & & \\
\hline
& x^{13} & & +x^{11} & & +x^9 & +x^8 & & +x^6 & +x^5 & +x^4 & +x^3 & & & +1
\end{array}
$$



---

# test2
## 對多項式取模

$h(x) =  x^{13}+x^{11}+x^9+x^6+x^5+x^4+x^3+1$ <br>
$h(x) \bmod p(x) = x^7+x^6+1$
<br><br>

$$
\hphantom{x^8+x^4+x^3+x+1\big)\,}
\def\arraystretch{1.5}
\begin{array}{rrrrrrrrrrrrrr}
 & & & & & & & & x^5 & & +x^3 & & & \\
\hline
\mathllap{x^8+x^4+x^3+x+1\big)\,}
x^{13} & & +x^{11} & & +x^9 & +x^8 & & +x^6 & +x^5 & +x^4 & +x^3 & & & +1\\
x^{13} & & & & +x^9 & +x^8 & & +x^6 & +x^5 & & & & & \\
\hline
 & & x^{11} & & & & & & & +x^4 & +x^3 & & & +1\\
 & & x^{11} & & & & +x^7 & +x^6 & & +x^4 & +x^3 & & & \\
\hline
 & & & & & & x^7 & +x^6 & & & & & & +1
\end{array}
$$

---

# test3
### 先對最高次方項超過$\;x^7\;$取模

$x^{13}+x^{11}+x^9+x^8+x^7 \bmod p(x) = x^5+x^4+x^3$

<br><br>

$$
\small
\hphantom{x^8+x^4+x^3+x+1\big)\,}
\def\arraystretch{1.5}
\begin{array}{rrrrrrrrrrrrrr}
 & & & & & & & & x^5 & & +x^3 & & & \\
\hline
\mathllap{x^8+x^4+x^3+x+1\big)\,}
x^{13} & & +x^{11} & & +x^9 & +x^8 & +x^7 & & & & & & & \\
x^{13} & & & & +x^9 & +x^8 & & +x^6 & +x^5 & & & & & \\
\hline
 & & x^{11} & & & & +x^7 & +x^6 & +x^5 & & & & & \\
 & & x^{11} & & & & +x^7 & +x^6 & & +x^4 & +x^3 & & & \\
\hline
 & & & & & & & & x^5 & +x^4 & +x^3 & & &
\end{array}
$$

---

# test4
回到$\;f(x) \times g(x)$，把 $\;x^{13}+x^{11}+x^9+x^8+x^7\;$ 換成 $\;x^5+x^4+x^3$
<br><br>

$$
\def\arraystretch{1.5}
\begin{array}{rrrrrrrrr}
 & & x^6 & & +x^4 & & +x^2 & +x & +1\\
\times &  x^7 & & & & & & +x & +1\\
\hline
 & & x^6 & & +x^4 & & +x^2 & +x & +1\\
 & x^7 & & +x^5 & & +x^3 & +x^2 & +x & \\
+ & & & x^5 & +x^4 & +x^3 & & & \\
\hline
 & x^7 & +x^6 & & & & & & +1
\end{array}
$$

<br><br>
結果和直接乘再模$\;p(x)\;$一樣。
<br>
我們可以透過先建立一個表，存$\;f(x)\;$乘以$\;x^n\;$後，再模$\; p(x)\;$的餘式。這個表可以省做除法的運算。

---

# 建表
$f(x) = x^6+x^4+x^2+x+1, \; p(x)=x^8+x^4+x^3+x+1$<br>

<Transform :scale="0.85" origin="top center">

|$n$|$f(x)\times x^n$|模$\;p(x)$|二進位|
|---|---|---|---|---|
|0  |$x^6+x^4+x^2+x+1$             |$x^6+x^4+x^2+x+1$  |$01010111$|
|1  |$x^7+x^5+x^3+x^2+x$           |$x^7+x^5+x^3+x^2+x$|$10101110$|
|2  |$x^8+x^6+x^4+x^3+x^2$         |$x^6+x^2+x+1$      |$01000111$|
|3  |$x^9+x^7+x^5+x^4+x^3$         |$x^7+x^3+x^2+x$    |$10001110$|
|4  |$x^{10}+x^8+x^7+x^5+x^4$      |$x^2+x+1$          |$00000111$|
|5  |$x^{11}+x^9+x^8+x^6+x^5$      |$x^3+x^2+x$        |$00001110$|
|6  |$x^{12}+x^{10}+x^9+x^7+x^6$   |$x^4+x^3+x^2$      |$00011100$|
|7  |$x^{13}+x^{11}+x^{10}+x^8+x^7$|$x^5+x^4+x^3$      |$00111000$|
</Transform>

---

# 利用 shift 與 xor 建表
從上表可以發現，乘以$\;x^n\;$相當於二進位的數字向左位移$\;n\;$次 ，之前也有提到，加減法可以透過 xor完成。<br>
接下來將說明，我們可以透過前一次的結果來往下算$\;f(x)\times x^n \bmod p(x)\;$的值<br>
<br>
設$\;a(x),\ g(x),\ r(x),\ p(x)\;$為$\;GF(2)[x]\;$的多項式，其中$\;p(x)\;$為不可約多項式。<br>
根據餘式定理，有以下等式：
$$
a(x) =g(x)p(x) + r(x)
$$

---

# 利用 shift 與 xor 建表
設$\;a(x)=f(x) \times x^{n-1}$
$$
\def\arraystretch{1.5}
\begin{aligned}
a(x) &=g(x)p(x) + r(x) \\
xa(x) &=xg(x)p(x) + xr(x)  &&\text{同乘}\;x \\
xa(x) \bmod p(x) &= xg(x)p(x) \bmod p(x) + xr(x) \bmod p(x) &&\text{同模}\;p(x) \\

xa(x) \bmod p(x) &= xr(x) \bmod p(x) \\
xf(x)\times x^{n-1} \bmod p(x) &= xr(x) \bmod p(x)  &&a(x)\text{用}f(x)\times x^{n-1} \text{帶入}\\
f(x)\times x^n \bmod p(x) &= xr(x) \bmod p(x)


\end{aligned}
$$

---

# 運算規則

$$
r_n(x) = 
\begin{cases}
f(x) \bmod p(x),  & n=0\\
xr_{n-1} \bmod p(x), & n \ge 1

\end{cases}
$$

