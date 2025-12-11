import QtQuick
import QtQuick.Controls
import QtQuick.Window

ApplicationWindow {
    id: window
    visible: true
    width: 900
    height: 620
    title: "Sistema de Reservación"

    // Fondo moderno degradado
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: "#1f2937" }   // gris azulado oscuro
            GradientStop { position: 1; color: "#111827" }   // casi negro
        }
    }

    // Vista de navegación
    StackView {
        id: stack
        anchors.fill: parent

        initialItem: "qrc:/qml/Login.qml"

        pushEnter: Transition {
            NumberAnimation { property: "x"; from: stack.width; to: 0; duration: 250; easing.type: Easing.InOutQuad }
            NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 250 }
        }

        popExit: Transition {
            NumberAnimation { property: "x"; from: 0; to: stack.width; duration: 250; easing.type: Easing.InOutQuad }
            NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 250 }
        }
    }

}
