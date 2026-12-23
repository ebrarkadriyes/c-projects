# Dynamic Telemetry List

Sıcaklık ölçümlerini `malloc`/`realloc` ile büyüyen bir listede tutan, menülü bir C konsol uygulaması. Önceki projedeki sabit diziyi dinamik belleğe çevirmek için yazdım.

Menüden dosyadan ölçüm yükleyebilir, elle ölçüm ekleyip silebilir, min/max/ortalamayı görebilir ve istediğin eşiğin üstündeki değerleri listeleyebilirsin. Girdiler `fgets` + `sscanf` ile kontrol edildiği için yanlış yazınca program takılmaz.

`data.txt` formatı (her satır `id sıcaklık`):

```
1 18.5
2 22.0
.
.
.
```
