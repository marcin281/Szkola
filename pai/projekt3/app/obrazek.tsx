import Image from "next/image";

export default function Obrazek({ obraz }: { obraz: string }) {
    return (
        <article className="karta">
            <Image src={obraz} alt="" width={500} height={500} />
        </article>
    );
}