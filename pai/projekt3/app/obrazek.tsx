
import Image from "next/image";

type ObrazekProps = {
  obraz: string;
  numer: number;
};

export default function Obrazek({
  obraz,
  numer,
}: ObrazekProps) {
  return (
    <article className="karta">
      <Image
        src={obraz}
        alt={`Realizacja AGDOM ${numer}`}
        width={600}
        height={450}
        sizes="(max-width: 700px) 100vw, 50vw"
      />
    </article>
  );
}
