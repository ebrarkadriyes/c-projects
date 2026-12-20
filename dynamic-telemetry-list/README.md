# Dynamic Telemetry List

Sıcaklık ölçümlerini dosyadan okuyup `malloc`/`realloc` ile büyüyen bir listede tutan C programı. Min, max, ortalamayı bulur, 60°C üstündeki değerleri işaretler, kayıt silebilir. 

Önceki projedeki sabit diziyi dinamik belleğe çevirmek için yazdım.

`data.txt` formatı (her satır `id sıcaklık`):

```
1 18.5
2 22.0
.
.
.
```

Çalıştırmak için:

```
gcc main.c -o telemetry
./telemetry
```
