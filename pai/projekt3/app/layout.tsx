import type { Metadata } from "next";
import "./globals.css";

export const metadata: Metadata = {
  title: "AGDOM | wnętrza i pomysły",
  description: "Prosta wizytówka pracowni AGDOM — wersja robocza.",
};

export default function RootLayout({ children }: LayoutProps<"/">) {
  return (
    <html lang="pl">
      <body>{children}</body>
    </html>
  );
}
