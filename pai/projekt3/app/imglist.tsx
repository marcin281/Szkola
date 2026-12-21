
import Obrazek from "./obrazek";

export default function Imglist() {
  const obrazy = [
    "image1.jpg",
    "image2.jpg",
    "image3.jpg",
    "image4.jpg",
  ];

  return (
    <section className="gallery section" id="realizacje">
      <div className="section-heading">
        <div>
          <p className="etykieta">NASZA PRACA</p>
          <h2>Realizacje</h2>
        </div>

        <p className="section-description">
          Kilka przykładów naszej pracy i urządzeń.
        </p>
      </div>

      <div className="obrazy">
        {obrazy.map((obraz, index) => (
          <Obrazek
            key={obraz}
            obraz={`/${obraz}`}
            numer={index + 1}
          />
        ))}
      </div>
    </section>
  );
}
