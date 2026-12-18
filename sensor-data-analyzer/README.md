# Sensor Data Analyzer

Dosyadan sıcaklık ölçümlerini okuyup min, max ve ortalamayı bulan, 60°C üstündeki değerleri işaretleyen küçük bir C programı.
C'yi tekrar öğrenirken yazdım.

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
gcc main.c -o analyzer
./analyzer
```