# Logger Doku

## Allgemeine Informationen
Die [main.cpp](main.cpp) Datei stellt das Testprogramm für den Logger dar.
Dem Testprogramm kann eine Anzahl an Threads als Startparameter übergeben werden.
Sollte kein Startparameter übergeben werden, so wird standardmäßig mit 2 Threads gearbeitet.

Der Inhalt des Logs kann durch die Nutzung von [logreader.cpp](output/logreader.cpp) im Testprogramm ausgegeben werden.
Alternativ kann der Output auch durch das Standalone Programm [logreaderIndependent.cpp](output/logreaderIndependent.cpp) ausgegeben werden.
Um die Ausgabe übersichtlich zu gestalten, besteht eine Paginierung von 20 Logeinträgen pro Seite.
Mehr Einträge können durch Drücken der Enter-Taste angezeigt werden.

## Nutzung des Loggers
Der Logger wird über die Header-Datei [logger.h](logger/Logger.h) eingebunden.
In der [CMakeLists.txt](CMakeLists.txt) Datei des Haupt- / Testprogramms ist der Logger als statische Bibliothek hinterlegt.

Die Nutzung der Loggers geschieht zum Teil über Makros, die in der [logger.h](logger/Logger.h) Datei definiert sind.
Dadurch wird die Nutzung des Loggers vereinfacht und weniger verbose.

# TODO: Hier noch eine Erklärung der Komponenten, die zum Loggen genutzt werden.
- REGISTER mit Atomic Wert
- LOG
- Logger::getInstance().pause()
- Logger::getInstance().resume()