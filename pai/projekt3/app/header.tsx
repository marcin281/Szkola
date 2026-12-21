
export default function Header() {
  return (
    <header className="site-header">
      <div className="header-inner">
        <a className="logo" href="#start">
          AGDOM<span>.</span>
        </a>

        <nav aria-label="Główna nawigacja">
          <a href="#oferta">Oferta</a>
          <a href="#realizacje">Realizacje</a>
          <a href="#onas">O nas</a>
          <a href="#kontakt">Kontakt</a>
        </nav>

        <a className="header-contact" href="#kontakt">
          Skontaktuj się
        </a>
      </div>
    </header>
  );
}
