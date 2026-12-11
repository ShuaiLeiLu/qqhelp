const offset = 8 * 3600_000;
export class FarmGameDate extends Date {
    constructor(value, month, date) {
        super(month === undefined ? value : Date.UTC(value, month, date) - offset);
    }
    wall() { return new Date(this.getTime() + offset); }
    getFullYear() { return this.wall().getUTCFullYear(); }
    getMonth() { return this.wall().getUTCMonth(); }
    getDate() { return this.wall().getUTCDate(); }
    getDay() { return this.wall().getUTCDay(); }
    getHours() { return this.wall().getUTCHours(); }
    getMinutes() { return this.wall().getUTCMinutes(); }
    getSeconds() { return this.wall().getUTCSeconds(); }
    setHours(hour, min, sec, ms) {
        return this.setTime(this.wall().setUTCHours(hour, min, sec, ms) - offset);
    }
    setDate(value) { return this.setTime(this.wall().setUTCDate(value) - offset); }
    toDateString() {
        if (!Number.isFinite(this.getTime()))
            return 'Invalid Date';
        // xiaotan compares these strings lexically, including the weekday prefix.
        const [weekday, day, month, year] = this.wall().toUTCString().split(' ');
        return [weekday.slice(0, 3), month, day, year].join(' ');
    }
}
