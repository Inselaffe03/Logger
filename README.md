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


## Den Logger verwenden
**Alle Funktionalitäten den Loggers sind über Makros aufzurufen, um absolute Nutzerfreundlichkeit zu ermöglichen.

1) Binde `Logger.h` in das jeweilige Programm ein:
    ```c++ 
    #include "Path/TO/Logger.h
    ```
2) Registriere den derzeitigen Thread/Task, um das Loggen zu ermöglichen. Auch nötig, wenn von main aus geloggt werden will. Der Aufruf `REGISTER()` selbst loggt ebenfalls, dass sich die eine Task angemeldet hat (siehe Punkt 4. ) :
     ```c++ 
   int id {REGISTER()};
    ```
3) Starte das Loggen
     ```c++ 
   //normales Loggen mit Zeitpunkt, TAG, Urheber und der Nachricht
   LOG("Wichtige Nachricht", "DEBUG"); 
   
   // verboses Loggen mit Zeitpunkt, Urheber, Nachricht 
   // sowie die File, die Line und die Funktion aus der vLOG aufgerufen wurde
   vLOG("Wichtig Nachricht", "DEBUG"); 
   ```
4) Es wird eine `log.txt` erstellt bzw. erweitert, um die Logs dort zu persistieren. Der Inhalt richtitet sich nach den Logs,
wobei die Nachricht als Hash vorliegt:
   ```text
   New Task registred [ID:0]
   [time: 12-12-2025 23:49:51] | [Main is logging] | [intern ID 0] | [message: 2662189062228717851]
   [time: 12-12-2025 23:49:51] | [Main is logging] | [intern ID 0] | [message: 2662189062228717851] | [file: /home/pat/CLionProjects/logger/main.cpp] | [line: 96] | [func: main]
   ```
5) Es ist möglich das Pausieren von Logs global für alle Threads/Task zu setzen oder für eine bestimmte ID, die durch REGISTER() returnd wurde.
      ```c++ 
   //pausiere alle angemeldeten Tasks
   PAUSE() 
   
   //pausiere einen angemeldeten Task
   PAUSE(0)
    ```
   Dadurch werden standardmäßig `LOG` und `vLOG` Aufrufe, die danach stattfinden nach `cerr` umgeleitet. Alternativ kann das Makro `TOGGLECERR()` dies ausschalten.