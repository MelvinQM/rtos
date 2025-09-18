# Realtime Operating Systems

## Opgaven Hoofdstuk 1
1. Omschrijf nauwkeurig wat een hard real-time embedded systeem is.
> Een hard real time systeem houdt in dat er alle deadlines die het systeem gedefineerd heeft gehaald moeten worden. Denk aan machines waar het levend bedreigend is als dit niet gebeurd.

2. Noem acht producten waarin een rtos is toegepast.
> - Vliegtuigen
> - Auto Rem systemen
> - Motor waarschuwing systemen
> - Ventilators
> - Fabriek robot systemen
> - 5G Modem
> - Olie en gas monitor systemen
> - Drones

3. Beschrijf de functie(s) van een BSP.
> Een board support package is een software module die geinstalleerd moet worden bij de ontwikkelomgeving. Deze module bevat onder andere drivers voor I/O-interfaces en bevat code om de hardware op het development board te initialiseren

4. Waartoe dient een target agent?
> Firmware op de board die communiceerd met de IDE van de host.

5. Leg uit wat cross-platform development inhoudt.
> Dit houdt in dat er geprogrammeerd wordt op apparaat A voor apparaat B. De target platform is dus niet dezelfde platform als de ontwikkel platform.

6. Noem 6 selectiecriteria voor de aanschaf van een operatingsysteem
> - Performance
> - Royalties
> - Support
> - Certification of OS
> - IDE 
> - Open source
> - Availability
> - Scalability

7. Wat is de betekenis van de “POSIX conformance” eigenschap ?
> De hele POSIX Api is supported (Compliance betekent alleen een deel van de API)

8. Zoek op https://blackberry.qnx.com/en twee ARM-developmentboards waarvoor er BSP’s beschikbaar zijn voor het operatingsysteem QNX.
> https://blackberry.qnx.com/en/developers/board-support-packages
> - AMD KRIA KD-240	
> - AMD KRIA KR-260

9. Wat is er bijzonder aan het rtos SALVO? (http://www.pumpkininc.com/)
> - Lage kosten
> - Lage programma en data geheugen

10. Schrijf een C-programma dat 5 pthreads (POSIX-threads) aanmaakt en dat elke thread
zijn rangnummer (1,2, …5) laat afdrukken met de printf-functie.
>

11. Schrijf een programmafragment dat een pthread aanmaakt met een stackgrootte gelijk aan
4 kB.
>

12. Met de POSIX-system call clock_gettime(…, …) kan de actuele tijd opgevraagd worden.
Schrijf een programmafragment dat de executietijd van een functie meet.
>
```c
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main() {
    struct timespec start, end;

    clock_gettime(CLOCK_REALTIME, &start);
    sleep(2);
    clock_gettime(CLOCK_REALTIME, &end);


    printf("Seconds since: %ld\n",  end.tv_sec - start.tv_sec);
    printf("Nano Seconds (Remainder): %ld\n",  end.tv_nsec - start.tv_nsec);

    return 0;
}
```

13. Leg uit hoe bij een system-call de mode van de cpu wordt omgeschakeld
> Als functies van de kernel gecalled worden moet er gewisseld worden tussen modes. De gebruikelijke user mode heeft geen toegang tot deze functies.

> - Doormiddel van een system call om gebruik te maken van de diensten van een operating system.
> - De argumenten/params van de system call en het nummer van de system call worden in bepaalde CPU-registers geplaatst (Elke system call heeft zijn eigen nummer).
> - De processor voert een software interrupt instructie uit. Deze speciale processor instructie zorgt ervoor dat de processor van user-mode naar de supervisory mode gaat ook wel kernel-mode genoemd. (De registers van de memory management unit zijn bijvoorbeeld alleen leesbaar in deze modus).
> - Er vindt een overschakeling plaats van de user-stack naar de kernel-stack en een aantal (of alle) general purpose registers worden op de kernel-stack geplaatst.
> - De code van de systeem-aanroep (de gevraagde dienst) wordt in de supervisory mode van de processor uitgevoerd.

## Opgaven Hoofdstuk 2
1. Wat houdt FIFO-scheduling in? (gebruik eventueel Internet als informatiebron) Is FIFO-scheduling geschikt voor real-time systemen?
>

2. Bij Round Robin scheduling kan men gewoonlijk een tijd-kwantum instellen. Leg uit wat de betekenis is van dit tijdkwantum.
>

3. In paragraaf 2.2 staat vermeld dat de systeemklok van een real-time operating systeem gewoonlijk een periodetijd heeft variërend van 1 tot 20 ms. Wat voor nadeel zit er aan een zeer kleine periodetijd (bijv. 10 μs) ? Is er ook een nadeel verbonden aan een grote waarde van de periodetijd (bijv 0,5 s)?
>

4. Het operating systeem freertos heeft een “Tickless Idle Mode”. Zoek in de documentatie
van freertos wat dit inhoudt.
>

5. Beschrijf de belangrijkste functies van een microkernel van een rtos.
>

6. De kernel van een operating systeem bevat een zogenaamde “dispatcher”. Zoek op internet wat de functie van een dispatcher is.
>

7 Beschrijf in pseudocode de opbouw van een periodieke taak.
>

8 Verklaar waarom de onderstaande code over het algemeen geen periodieke taak oplevert.
```c++
void ReadSensorData ()
{
    while (1)
    {
        Do_Work; // read sensor data
        sleep(periodetijd);
    }
}
```
Hint: denk aan context switches.
>

9 Beschrijf de typische opbouw van een hard real-time Linux operating systeem.
>

10 Een hard real-time embedded systeem heeft drie periodieke taken die via I/O interfaces met de omgeving communiceren. De eindtijdstippen van de perioden zijn tevens deadline-momenten. Voor het einde van elke periode moet elke taak een bepaalde bewerking hebben voltooid. In de onderstaande tabel staat van elke thread de periodetijd en de bewerkingstijd per periode vermeld. Neem aan dat op tijdstip t = 0 alle threads klaar staan voor dataverwerking. Geef in een timings-diagram weer hoe de scheduling verloopt bij toepassing van het earliest deadline first algoritme. Worden alle deadlines gehaald ?
>

11. Als opgave 9, maar nu op basis van rate monotonic scheduling.
>


## Opgaven hoofdstuk 3
1. Wat is een race-conditie?
> Een bug die voorkomt als 2 of meer threads dezelfde memory lezen en bewerken, dit veroorzaakt onverwachte resultaten.

2. In thread A moet codeblok A en in thread B moet codeblok B uitgevoerd worden.
Pas als codeblok A en codeblok B beide uitgevoerd zijn, moet in thread C een codeblok C
worden uitgevoerd.
a) Beschrijf hoe men met behulp van een tellende semafoor dit synchronisatieprobleem
kan oplossen.
> Een tellende semafoor houdt een teller bij. Thread A en Thread B signaleren allebei de semafoor waardoor de teller omhoog gaat naar 2. Code block C wacht twee keer op een semafoor signaal dus zal pas doorgaan met zijn code als de teller 2x is gesignaleerd. Codeblock 2 voert een wait functie uit die wacht tot de teller op 1 gesprongen wordt. Deze wait functie zal de teller dan weer naar 0 zetten. Codeblock c doet dit dan 2x voor beide signalen waar hij op moet wachten.


b) Beschrijf hoe men met behulp van binaire semaforen dit synchronisatieprobleem kan
oplossen.
> Een binaire semafoor kan alleen 0 of 1 zijn. Hiervoor moeten dus 2 aparte semaforen aangemaakt worden. Codeblock C wacht dan op zowel de Thread A semafoor als de Thread B semafoor.

3. Wat verstaat men onder een kritieke sectie (in de context van semaforen)?
> Een deel van een programma die gedeelde memory gebruikt.

4. Wat is een atomaire functie?
> Een functie waar geen context switching mogelijk is.

5. Een operating systeem beheert bij elke semafoor een rij (queue). Wat zijn de elementen van zo’n queue ?
> Thread Id's van threads die de functie semTake() gecalled hebben wanneer de State S 0 was. Dus de queue houdt een lijst bij van thread id's die geen toegang hebben. (Soort wachtrij)

6. Beschouw de onderstaande softwarematige oplossing voor wederzijdse uitsluiting. De vlaggen (flag[0] en flag[1]) zijn op 0 geïnitialiseerd. Leg uit dat bij deze oplossing een deadlock kan ontstaan.
>

![alt text](assets/threads2.png)

7. Een bekende softwarematige oplossing voor wederzijdse uitsluiting is het algoritme van
Peterson. Bestudeer het algoritme van Peterson. Welke groot nadeel kleeft er aan dit algoritme?
> 

![alt text](assets/threads.png)

8. Geef een beschrijving van de volgende begrippen:
a) mutex b) monitor
>

9. Zoek op internet wat het “producer-consumer probleem” inhoudt. Beschrijf vervolgens in
eigen woorden wat dit probleem inhoudt.
>

10. Geef een korte omschrijving van prioriteitsinversie. Noem verder een algoritme om
prioriteitsinversie te vermijden.
>

11 Leg uit hoe het priority inheritance algoritme functioneert.
>

12 Geef een voorbeeld in pseudocode met semaforen waarbij een deadlock kan ontstaan.
>

13 Gegeven zijn de threads. In de 6 threads moeten respectievelijk codefragmenten A, B, C, D, E en F worden uitgevoerd in de volgorde zoals weergegeven in de ondrestaande figuur. Geef een oplossing voor dit synchronisatieprobleem (in pseudocode).
>

14. Leg uit waarom er na disabling van hardware-interrupts geen context switch mogelijk is.
>

15. Geef in pseudocode een mogelijke implementatie van de semTake()-functie gebaseerd op
interrupt-diasabling.
>

16. Wat is een thread-safe function (zoek op op internet)?
>

Leg uit waarom de onderstaande functie niet thread-safe is. Breng vervolgens een
wijziging in de functie aan zodanig dat de functie wel thread-safe wordt.
>
```c++
char arr[10];
int index=0;
int func (char c)
{ 
    arr[index]=c;
    index++;
    return index;
}
```