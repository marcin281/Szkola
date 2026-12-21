
export default function Main() {
  return (
    <main id="start">
      <section className="hero">
        <div className="hero-content">
          <p className="etykieta">AGDOM / SERWIS AGD</p>

          <h1>
            Naprawiamy sprzęt.
            <br />
            <span>Przywracamy sprawność.</span>
          </h1>

          <p className="lead">
            Fachowa naprawa sprzętu AGD. Pomagamy przywrócić
            sprawność urządzeniom, z których korzystasz każdego dnia.
          </p>

          <div className="hero-actions">
            <a href="#kontakt" className="button-primary">
              Skontaktuj się z nami
            </a>

            <a href="#oferta" className="button-secondary">
              Zobacz ofertę
            </a>
          </div>
        </div>

        <div className="hero-side">
          <span className="side-number">01</span>
          <p>Serwis i naprawa sprzętu AGD</p>
          <div className="side-line" />
          <span className="side-caption">AGDOM — solidna pomoc w domu</span>
        </div>
      </section>

      <section className="offer section" id="oferta">
        <div className="section-heading">
          <div>
            <p className="etykieta">CO ROBIMY</p>
            <h2>Nasza oferta</h2>
          </div>

          <p className="section-description">
            Zajmujemy się naprawą urządzeń AGD, dbając o ich
            sprawność i dalsze użytkowanie.
          </p>
        </div>

        <div className="offer-grid">
          <article className="offer-item">
            <span className="item-number">01</span>
            <h3>Pralki</h3>
            <p>Diagnostyka i naprawa usterek pralek.</p>
          </article>

          <article className="offer-item">
            <span className="item-number">02</span>
            <h3>Zmywarki</h3>
            <p>Pomoc w przypadku problemów z działaniem zmywarek.</p>
          </article>

          <article className="offer-item">
            <span className="item-number">03</span>
            <h3>Lodówki</h3>
            <p>Naprawa i diagnostyka urządzeń chłodniczych.</p>
          </article>

          <article className="offer-item">
            <span className="item-number">04</span>
            <h3>Inny sprzęt AGD</h3>
            <p>Skontaktuj się z nami i zapytaj o możliwość naprawy.</p>
          </article>
        </div>
      </section>

      <section className="about section" id="onas">
        <div className="about-label">
          <p className="etykieta">KILKA SŁÓW O NAS</p>
          <span>AGDOM / 2026</span>
        </div>

        <div className="about-content">
          <h2>
            Dobry serwis zaczyna się od
            <span> rzetelnej diagnozy.</span>
          </h2>

          <p>
            Wiemy, jak uciążliwa potrafi być awaria sprzętu
            domowego. Dlatego stawiamy na konkretne podejście,
            uczciwą ocenę problemu i praktyczne rozwiązania.
          </p>

          <p>
            Naszym celem jest naprawa urządzeń, które mogą
            jeszcze długo i sprawnie służyć w Twoim domu.
          </p>

          <a href="#kontakt" className="text-link">
            Porozmawiajmy o naprawie →
          </a>
        </div>
      </section>

      <section className="contact section" id="kontakt">
        <div>
          <p className="etykieta">MASZ PYTANIE?</p>
          <h2>Porozmawiajmy o naprawie.</h2>
          <p>
            Opisz problem ze swoim urządzeniem i skontaktuj się
            z nami, aby ustalić szczegóły.
          </p>
        </div>

        <a className="button-light" href="mailto:TWOJ-EMAIL">
          Napisz do nas
        </a>
      </section>
    </main>
  );
}
