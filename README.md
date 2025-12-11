🍽️ Sistema de Reservación de Mesas – Cliente (Proyecto ALSE)


📌 Resumen

Aplicación de escritorio hecha en Qt Quick (QML) y C++ que permite ver las mesas del restaurante y crear reservas. Incluye una base de datos SQLite con un usuario de prueba: demo / demo.



🧩 Requisitos

Qt 6 (con Quick y Sql)

CMake 3.16 o superior

Qt Creator (proyecto CMake)



▶️ Cómo ejecutarlo

Descomprime el ZIP en tu carpeta de proyectos.

Abre el archivo CMakeLists.txt desde Qt Creator.

Selecciona tu kit (por ejemplo, Desktop Qt 6.x).

Compila y ejecuta. Si la base de datos no se copia automáticamente, la aplicación copiará la que viene en los recursos la primera vez que se abra.

Inicia sesión con el usuario demo y la contraseña demo.




📂 Estructura del proyecto

main.cpp → arranque de la app y registro del modelo.

databasemanager.* → manejo de SQLite y funciones que uso desde QML.

reservationmodel.* → modelo basado en QAbstractListModel para QML.

qml/ → pantallas como Login, MainView y AddReservationDialog.

assets/restaurant.db → base de datos inicial con las tablas y el usuario de prueba.




📝 Notas

Las contraseñas están en texto plano porque es un proyecto de práctica.

Las fechas y horas están manejadas como texto para facilitar su uso con QML.

Se pueden agregar mejoras como editar o eliminar reservas, validaciones, etc.