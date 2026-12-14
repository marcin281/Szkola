import Obrazek from "./obrazek";

export default function Imglist() {
    return (
        <div className="obrazy">
            {["image1.jpg", "image2.jpg", "image3.jpg", "image4.jpg"].map((obraz) => (
                <Obrazek key={obraz} obraz={`/${obraz}`} />
            ))}
        </div>
    );
}