# bspline2
以下の記事に掲載した、任意の点を通るB-スプライン曲線を求めるサンプルアプリです。<br>

[Qiita - 任意の点を通るB-スプライン曲線を求める（その1）](https://qiita.com/kumanomi1000/items/1790486285cafc0d444b)<br>
[Qiita - 任意の点を通るB-スプライン曲線を求める（その2 実装編）](https://qiita.com/kumanomi1000/items/1a98ff1d7ad000286850)<br>

- bspline2.pro main.cpp, mainwindow.h, mainwindow.cpp, mainwindow.ui<br>Qtサンプルアプリ
- bspline2.zip<br>Windows 11上のQt 6.9.1 + MSVC2022 64bitでビルドした実行ファイル。Qtランタイムライブラリが必要。

&emsp;<img src="img/fig2.png">

- 起動して、枠内の任意の位置をクリックすると通過点が設定されます。4点以上設定するとB-スプライン曲線と制御点が表示されます。
- さらにクリックすると通過点が追加設定され、B-スプライン曲線と制御点が更新されます。

