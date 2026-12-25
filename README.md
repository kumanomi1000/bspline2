# bspline2
以下の記事に掲載した、任意の点を通るB-スプライン曲線を求めるサンプルアプリです。<br>
A Qt sample application, deriving B-spline curve that passes through arbitrary points.<br>

[Qiita - 任意の点を通るB-スプライン曲線を求める（その1）](https://qiita.com/kumanomi1000/items/1790486285cafc0d444b)<br>
[Qiita - 任意の点を通るB-スプライン曲線を求める（その2 実装編）](https://qiita.com/kumanomi1000/items/1a98ff1d7ad000286850)<br>

[Qiita - Deriving B-spline curve that passes through arbitrary points (Part 1)](https://qiita.com/kumanomi1000/items/04cd81573d26e8f51228)<br>
[Qiita - Deriving B-spline curve that passes through arbitrary points (Part 2 Implementation)](https://qiita.com/kumanomi1000/items/9c12d637564b7bcd9d30)<br>

- bspline2.pro main.cpp, mainwindow.h, mainwindow.cpp, mainwindow.ui<br>Qtサンプルアプリ<br>Qt sample application
- bspline2.zip<br>Windows 11上のQt 6.9.1 + MSVC2022 64bitでビルドした実行ファイル。Qtランタイムライブラリが必要。<br>Executable built on Windows 11 using Qt 6.9.1 and MSVC2022 64-bit. Requires Qt runtime libraries.

&emsp;<img src="img/fig2.png">

- 起動して、枠内の任意の位置をクリックすると通過点が設定されます。4点以上設定するとB-スプライン曲線と制御点が表示されます。<br>
Launch the application, and clicking anywhere within the frame sets a passing point. Setting four or more points will display a B-spline curve and its control points.
- さらにクリックすると通過点が追加設定され、B-スプライン曲線と制御点が更新されます。<br>
Clicking further will add more passing points, and the B-spline curve and control points will be updated accordingly.
