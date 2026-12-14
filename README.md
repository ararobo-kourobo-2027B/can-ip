# can-ip

can ipはまず初期化をする前に使用するバスを書きます、
can ip．hpp内のadd bus関数です。この関数には、hfdcanの値を入れます。
can ip add busで、busを追加したら、同じくcan ip.hppないのinitを実行します。
initはcanの初期化を行います。fdcanかcanかは内部で自動で認識します、なのでcubemxの設定は間違えないで下さい。
ここまでがクライアント(スレーブ側)とサーバー(マスター側)共通の初期化です、ここからは、クライアントとサーバーで処理が違います。

# クライアント

クライアントは、can ip client.hppを使います。



# サーバー