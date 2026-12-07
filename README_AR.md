# Student Management System — C++ Web App

مشروع ويب لإدارة الطلاب باستخدام:
- **C++ + Crow** لتشغيل خادم الويب وواجهات API.
- **SQLite** لحفظ بيانات الطلاب بصورة دائمة.
- **HTML / CSS / JavaScript** للواجهة الأمامية.

## الوظائف
- إضافة طالب (ID، الاسم، العمر).
- عرض جميع الطلاب.
- البحث بالرقم أو الاسم.
- حذف طالب.
- منع تكرار ID.
- حفظ البيانات في `data/students.db`.

## متطلبات Windows
1. Visual Studio 2022 مع workload: **Desktop development with C++**.
2. CMake.
3. Git.
4. VS Code مع إضافتي **C/C++** و **CMake Tools**.
5. vcpkg.

## التثبيت لأول مرة

افتح PowerShell:

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat
```

إذا كان vcpkg مثبتًا عندك بالفعل، استخدم مساره بدل `C:\vcpkg`.

## فتح المشروع

افتح مجلد المشروع في VS Code، ثم افتح Terminal داخل مجلد المشروع.

نفّذ:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

أول إعداد سيحمّل مكتبات Crow و SQLite من vcpkg، لذلك يحتاج اتصال إنترنت وقد يستغرق بعض الوقت.

## تشغيل الموقع

من مجلد المشروع:

```powershell
.\build\Release\student_manager.exe
```

إذا أنشأ CMake الملف التنفيذي في `build` مباشرة بدل `build\Release`، شغّل:

```powershell
.\build\student_manager.exe
```

افتح المتصفح على:

**http://localhost:18080**

اترك نافذة التيرمنال مفتوحة أثناء استخدام الموقع. لإيقاف الخادم اضغط `Ctrl + C`.

## أين تُحفظ البيانات؟
قاعدة البيانات تنشأ تلقائيًا في:

`data/students.db`

لا تحذف هذا الملف إذا أردت الاحتفاظ بسجلات الطلاب.

## اختبار سريع
1. أضف طالبًا برقم `101` واسم `Sara` وعمر `19`.
2. ابحث عن `101` أو `Sara`.
3. جرّب إضافة ID `101` مرة ثانية؛ يجب أن يرفضه النظام.
4. احذف الطالب.
5. أعد تشغيل الخادم؛ السجلات غير المحذوفة تبقى محفوظة.

## ملاحظات
- هذا نموذج تعليمي يعمل محليًا على جهازك، وليس جاهزًا للنشر العام على الإنترنت.
- لا يحتوي على تسجيل دخول أو صلاحيات مستخدمين.
- لا تفتح منفذ الخادم على الإنترنت العام دون إضافة حماية مناسبة.
- إذا فشل CMake في العثور على المكتبات، تأكد أنك تستخدم مسار vcpkg الصحيح وأن VS 2022 C++ workload مثبت.
