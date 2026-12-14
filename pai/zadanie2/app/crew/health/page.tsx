
"use client";
import { useEffect, useState } from "react";

type Booking = {
  id: string;
  user: string;
  room: string;
  date: string;
  start: string;
  end: string;
};

export default function CrewHealth() {
  const [crew, setCrew] = useState<{name: string}[]>([]);
  const [bookings, setBookings] = useState<Booking[]>([]);
  const [user, setUser] = useState("");
  const [room, setRoom] = useState("");
  const [date, setDate] = useState("");
  const [start, setStart] = useState("08:00");
  const [end, setEnd] = useState("08:30");
  const [message, setMessage] = useState("");

  useEffect(() => {
    setCrew(JSON.parse(localStorage.getItem("crew") || "[]"));
    setBookings(JSON.parse(localStorage.getItem("trainingBookings") || "[]"));
    setDate(new Date().toISOString().slice(0, 10));
  }, []);

  const save = (e: React.FormEvent) => {
    e.preventDefault();

    if (end <= start) return setMessage("Nieprawidłowe godziny.");

    const conflict = bookings.some(b =>
      b.date === date &&
      b.room === room &&
      start < new Date(new Date(`2000-01-01T${b.end}`).getTime() + 5 * 60000).toTimeString().slice(0, 5) &&
      end > new Date(new Date(`2000-01-01T${b.start}`).getTime() - 5 * 60000).toTimeString().slice(0, 5)
    );

    if (conflict) return setMessage("Pokój jest zajęty.");

    const updated = [...bookings, {
      id: crypto.randomUUID(), user, room, date, start, end
    }];

    localStorage.setItem("trainingBookings", JSON.stringify(updated));
    setBookings(updated);
    setMessage("Zarezerwowano!");
  };

  const remove = (id: string) => {
    const updated = bookings.filter(b => b.id !== id);
    localStorage.setItem("trainingBookings", JSON.stringify(updated));
    setBookings(updated);
  };

  return (
    <main className="health-content">
      <form className="booking-form" onSubmit={save}>
        <label>UŻYTKOWNIK
          <select value={user} onChange={e => setUser(e.target.value)}>
            <option value="">Wybierz użytkownika</option>
            {crew.map(c => <option key={c.name}>{c.name}</option>)}
          </select>
        </label>

        {user && <label>POKÓJ
          <select value={room} onChange={e => setRoom(e.target.value)}>
            <option value="">Wybierz pokój</option>
            <option value="oddechowy">Oddechowy</option>
            <option value="fizyczny">Fizyczny</option>
          </select>
        </label>}

        {user && room && (
          <div className="calendar-fields">
            <label>DZIEŃ<input type="date" value={date} onChange={e => setDate(e.target.value)} /></label>
            <label>OD<input type="time" value={start} onChange={e => setStart(e.target.value)} /></label>
            <label>DO<input type="time" value={end} onChange={e => setEnd(e.target.value)} /></label>
            <button type="submit">ZAREZERWUJ</button>
          </div>
        )}

        {message && <p>{message}</p>}
      </form>

      {user && room && (
        <section className="schedule">
          <h3>TERMINY — {date}</h3>
          {bookings.filter(b => b.date === date && b.room === room).map(b => (
            <div className="booking-row" key={b.id}>
              <strong>{b.start}–{b.end}</strong>
              <span>{b.user}</span>
              <button type="button" onClick={() => remove(b.id)}>USUŃ</button>
            </div>
          ))}
        </section>
      )}
    </main>
  );
}
