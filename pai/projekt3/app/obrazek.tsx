import Image from "next/image";

type ObrazekProps = {
    obraz: string;
};

export default function Obrazek({ obraz }: ObrazekProps) {
    return (
        <div>
            <Image
                src={obraz}
                alt="Obrazek"
                height={500}
                width={500}
            />
        </div>
    );
}