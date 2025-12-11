import { Component, signal } from '@angular/core';

@Component({
  selector: 'app-led-control',
  imports: [],
  templateUrl: './led-control.html',
  styleUrl: './led-control.css',
})
export class LedControl {

  estadoLed1 = signal(false);
  estadoLed2 = signal(false);
  estadoLed3 = signal(false);
  estadoLed4 = signal(false);

  private led1TimerId: any = null;

  encender1() {
    if (this.led1TimerId) {
      clearTimeout(this.led1TimerId);
      this.led1TimerId = null;
    }
    this.estadoLed1.set(true);
    fetch("http://172.16.100.6/LED1/ON");
  }

  apagar1() {
    if (this.led1TimerId) {
      clearTimeout(this.led1TimerId);
      this.led1TimerId = null;
    }
    this.estadoLed1.set(false);
    fetch("http://172.16.100.6/LED1/OFF");
  }

  encender1WithDelay(secondsStr: string) {
    const secs = parseInt(String(secondsStr), 10);
    if (!secs || secs <= 0) {
      this.encender1();
      return;
    }

    this.encender1();

    if (this.led1TimerId) {
      clearTimeout(this.led1TimerId);
    }

    this.led1TimerId = setTimeout(() => {
      this.apagar1();
      this.led1TimerId = null;
    }, secs * 1000);
  }

  encender2() {
    this.estadoLed2.set(true);
    fetch("http://172.16.100.6/LED2/ON");
  }

  apagar2() {
    this.estadoLed2.set(false);
    fetch("http://172.16.100.6/LED2/OFF");
  }

  encender3() {
    this.estadoLed3.set(true);
    fetch("http://172.16.100.6/LED3/ON");
  }

  apagar3() {
    this.estadoLed3.set(false);
    fetch("http://172.16.100.6/LED3/OFF");
  }

  encender4() {
    this.estadoLed4.set(true);
    fetch("http://172.16.100.6/LED4/ON");
  }

  apagar4() {
    this.estadoLed4.set(false);
    fetch("http://172.16.100.6/LED4/OFF");
  }

  anyLedOn() {
    return this.estadoLed1() || this.estadoLed2() || this.estadoLed3() || this.estadoLed4();
  }

}
