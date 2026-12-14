import Image from "next/image";

export default function Header() {
  return (
    <header>
      <div className="header-inner">
        <a className="logo" href="#start">AGDOM<span>.</span></a>
        <nav aria-label="Główna nawigacja">
          <a href="#oferta">Oferta</a>
          <a href="#realizacje">Realizacje</a>
          <a href="#kontakt">Kontakt</a>
        </nav>
        <Image src="/obrazek.jpg" alt="Fragment wnętrza" height={70} width={70} />
      </div>
    </header>
  );
}
