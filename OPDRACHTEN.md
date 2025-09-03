# Realtime Operating Systems

## Opgaven hoofdstuk 1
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

8. Zoek op https://blackberry.qnx.com/en twee ARM-developmentboards waarvoor er BSP’s beschikbaar zijn voor het operatingsysteem QNX. ()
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

13. Leg uit hoe bij een system-call de mode van de cpu wordt omgeschakeld
> Als functies van de kernel gecalled worden moet er gewisseld worden tussen modes. De gebruikelijke user mode heeft geen toegang tot deze functies.

> - Doormiddel van een system call om gebruik te maken van de diensten van een operating system.
> - De argumenten/params van de system call en het nummer van de system call worden in bepaalde CPU-registers geplaatst (Elke system call heeft zijn eigen nummer).
> - De processor voert een software interrupt instructie uit. Deze speciale processor instructie zorgt ervoor dat de processor van user-mode naar de supervisory mode gaat ook wel kernel-mode genoemd. (De registers van de memory management unit zijn bijvoorbeeld alleen leesbaar in deze modus).
> - Er vindt een overschakeling plaats van de user-stack naar de kernel-stack en een aantal (of alle) general purpose registers worden op de kernel-stack geplaatst.
> - De code van de systeem-aanroep (de gevraagde dienst) wordt in de supervisory mode van de processor uitgevoerd.
