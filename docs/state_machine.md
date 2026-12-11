# ماشین حالت سیستم (Finite State Machine)

## ۱. معرفی
برای کنترل چراغ‌های تقاطع، از ماشین حالت محدود استفاده می‌شود. هر حالت نشان‌دهنده وضعیت مشخصی از چراغ‌های راهنمایی است.

## ۲. حالت‌های سیستم

| حالت | توضیحات |
|---|---|
| NS_GREEN | مسیر شمالی-جنوبی سبز است. |
| NS_YELLOW | مسیر شمالی-جنوبی زرد است. |
| EW_GREEN | مسیر شرقی-غربی سبز است. |
| EW_YELLOW | مسیر شرقی-غربی زرد است. |
| PEDESTRIAN | چراغ عبور عابر پیاده فعال است. |
| EMERGENCY | سیستم در وضعیت اضطراری قرار دارد. |
| NIGHT | سیستم در حالت شب قرار دارد. |

## ۳. نمودار ماشین حالت

```mermaid
stateDiagram-v2
    [*] --> NS_GREEN
    NS_GREEN --> NS_YELLOW: پایان زمان سبز
    NS_YELLOW --> EW_GREEN: پایان زمان زرد
    EW_GREEN --> EW_YELLOW: پایان زمان سبز
    EW_YELLOW --> NS_GREEN: پایان زمان زرد
    NS_GREEN --> PEDESTRIAN: درخواست عابر
    EW_GREEN --> PEDESTRIAN: درخواست عابر
    PEDESTRIAN --> NS_GREEN: پایان عبور عابر
    NS_GREEN --> EMERGENCY: تشخیص اضطراری
    EW_GREEN --> EMERGENCY: تشخیص اضطراری
    EMERGENCY --> NS_GREEN: پایان وضعیت اضطراری
    NS_GREEN --> NIGHT: فعال شدن حالت شب
    NIGHT --> NS_GREEN: غیرفعال شدن حالت شب
