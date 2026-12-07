import Image from "next/image";
export default function Header() {
  return (
    <header>
        <h1>AGDOM</h1>
            <Image
                src="/obrazek.jpg"
                alt="Obrazek"
                height={500}
                width={500}
            />
    </header>
  );
}